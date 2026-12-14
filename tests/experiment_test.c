// SPDX-License-Identifier: MIT
#include "../src/experiment.h"
#include <assert.h>
int main(void)
{
    TG g = { 0 };
    assert(sizeof(models) / sizeof(*models) == TG_MODES && sizeof(rules) / sizeof(*rules) == TG_MODES);
    for (unsigned m = 0; m < TG_CUSTOM; m++) {
        start_model(&g, m);
        tg_step(&g);
        assert(g.population);
    }
    for (unsigned i = 0; i < sizeof(names) / sizeof(*names); i++) {
        for (unsigned r = 0; r < 4; r++) {
            tg_mode(&g, TG_LIFE);
            stamp(&g, i, 48, 16, r, r % 2);
            assert(g.population);
            stamp(&g, i, 0, 0, r, 0);
            stamp(&g, i, 95, 31, r, 1);
        }
    }
    start_model(&g, TG_HIGH);
    for (int i = 0; i < 12; i++)
        tg_step(&g);
    assert(g.population == 24);
    start_model(&g, TG_LIFE);
    TG custom = g;
    assert(!tg_rule(&custom, "B9/S3") && !tg_rule(&custom, "B33/S") && !tg_rule(&custom, "B/S/"));
    assert(tg_rule(&custom, "B3/S23"));
    for (int i = 0; i < 32; i++) {
        tg_step(&g);
        tg_step(&custom);
        assert(!memcmp(g.cell, custom.cell, TG_N));
    }
    assert(save_board(&custom, "rule", "stage"));
    assert(load_board(&custom, "rule"));
    assert(custom.birth == 8 && custom.survival == 12);
    TG old = g;
    assert(export_data(&g, "data", 0));
    assert(export_data(&g, "image", 1));
    assert(!memcmp(&old, &g, sizeof g));
    FILE* f = fopen("data", "r");
    int lines = 0;
    int c;
    while ((c = fgetc(f)) != EOF)
        lines += c == '\n';
    fclose(f);
    assert(lines == 502);
    assert(save_board(&g, "snap", "stage"));
    assert(load_board(&g, "snap"));
    puts("Model, stamp and export tests passed");
}
