// SPDX-License-Identifier: MIT
#include "../src/engine.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for (unsigned mode = 0; mode < TG_MODES; ++mode) {
        for (unsigned wrap = 0; wrap < 2; ++wrap) {
            TG g = { 0 };
            tg_mode(&g, mode);
            g.wrap = wrap;
            if (mode == TG_CUSTOM)
                assert(tg_rule(&g, "B36/S23"));
            TG previous = g;
            for (unsigned seed = 1; seed <= 32; ++seed) {
                tg_random(&g, seed);
                assert(g.mode == mode && g.wrap == wrap && g.generation == 0);
                assert(g.population && g.population < TG_N);
                assert(memcmp(previous.cell, g.cell, TG_N));
                previous = g;
                unsigned count = 0;
                for (int i = 0; i < TG_N; ++i) {
                    assert(g.cell[i] < tg_states(&g));
                    count += g.cell[i] != 0;
                }
                assert(count == g.population);
                for (unsigned step = 1; step <= 8; ++step) {
                    TG before = g;
                    tg_step(&g);
                    assert(g.generation == step);
                    assert(memcmp(before.cell, g.cell, TG_N));
                }
            }
        }
        printf("Random model %u passed 64 boards\n", mode);
    }
}
