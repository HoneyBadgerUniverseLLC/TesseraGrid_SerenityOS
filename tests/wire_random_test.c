// SPDX-License-Identifier: MIT
#include "../src/engine.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    TG g = { 0 }, reference = { 0 };
    tg_mode(&g, TG_WIRE);
    tg_mode(&reference, TG_WIRE);
    tg_random(&reference, 1);
    for (unsigned seed = 0; seed < 16; ++seed) {
        g.wrap = seed % 2;
        tg_random(&g, seed);
        if (seed == 1)
            assert(!memcmp(reference.cell, g.cell, TG_N));
        if (seed == 2)
            assert(memcmp(reference.cell, g.cell, TG_N));
        unsigned long population = g.population;
        for (int step = 0; step < 128; ++step) {
            unsigned char previous[TG_N];
            memcpy(previous, g.cell, TG_N);
            tg_step(&g);
            assert(memcmp(previous, g.cell, TG_N));
            assert(memchr(g.cell, 2, TG_N) && memchr(g.cell, 3, TG_N));
            assert(g.population == population);
        }
    }
    puts("Wireworld random boards moved for 2,048 steps");
}
