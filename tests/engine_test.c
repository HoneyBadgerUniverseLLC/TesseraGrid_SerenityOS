/* SPDX-License-Identifier: MIT */
#include "../src/engine.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    TG g, h;
    unsigned i;
    memset(&g, 0, sizeof g);
    memset(&h, 0, sizeof h);
    tg_pattern(&g, 2);
    tg_step(&g);
    assert(g.population == 4 && g.generation == 1);
    tg_pattern(&g, 1);
    tg_step(&g);
    assert(g.population == 3 && g.cell[15 * TG_W + 48] && g.cell[17 * TG_W + 48]);
    tg_pattern(&g, 0);
    memcpy(h.cell, g.cell, TG_N);
    for (i = 0; i < 4; i++)
        tg_step(&g);
    assert(g.population == 5);
    for (i = 0; i < TG_N - TG_W - 1; i++)
        if (h.cell[i])
            assert(g.cell[i + TG_W + 1]);
    tg_clear(&g);
    g.wrap = 1;
    tg_set(&g, 95, 0, 1);
    tg_set(&g, 0, 0, 1);
    tg_set(&g, 1, 0, 1);
    tg_step(&g);
    assert(g.cell[31 * TG_W]);
    tg_clear(&g);
    g.wrap = 0;
    tg_set(&g, 95, 0, 1);
    tg_set(&g, 0, 0, 1);
    tg_set(&g, 1, 0, 1);
    tg_step(&g);
    assert(!g.population);
    tg_mode(&g, TG_HIGH);
    tg_set(&g, 10, 10, 1);
    tg_set(&g, 11, 10, 1);
    tg_set(&g, 12, 10, 1);
    tg_set(&g, 10, 11, 1);
    tg_set(&g, 12, 11, 1);
    tg_set(&g, 10, 12, 1);
    tg_step(&g);
    assert(g.cell[11 * TG_W + 11]);
    tg_mode(&g, TG_BRAIN);
    tg_set(&g, 10, 10, 1);
    tg_set(&g, 11, 10, 1);
    tg_step(&g);
    assert(g.cell[10 * TG_W + 10] == 2 && g.cell[9 * TG_W + 10] == 1);
    tg_pattern(&g, 3);
    for (i = 0; i < 32; i++)
        tg_step(&g);
    assert(g.population == 32 && g.cell[16 * TG_W + 40] == 2);
    tg_mode(&g, TG_ANT);
    tg_step(&g);
    assert(g.ax == 49 && g.ay == 16 && g.population == 1);
    tg_mode(&g, TG_LIFE);
    tg_random(&g, 123);
    tg_random(&h, 123);
    assert(!memcmp(g.cell, h.cell, TG_N));
    tg_set(&g, -1, 0, 1);
    tg_set(&g, TG_W, 0, 1);
    assert(g.population == h.population);
    printf("Engine tests passed; state size %lu bytes\n", (unsigned long)sizeof g);
    return 0;
}
