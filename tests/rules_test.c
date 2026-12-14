// SPDX-License-Identifier: MIT
#include "../src/engine.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void compare(unsigned model, char const* rule)
{
    TG builtin = { 0 };
    tg_mode(&builtin, model);
    for (unsigned live = 0; live < 2; ++live) {
        for (int neighbors = 0; neighbors <= 8; ++neighbors) {
            tg_clear(&builtin);
            tg_set(&builtin, 3, 3, live);
            int remaining = neighbors;
            for (int y = 2; y <= 4; ++y) {
                for (int x = 2; x <= 4; ++x) {
                    if ((x != 3 || y != 3) && remaining > 0) {
                        tg_set(&builtin, x, y, 1);
                        --remaining;
                    }
                }
            }
            TG custom = builtin;
            assert(tg_rule(&custom, rule));
            tg_step(&builtin);
            tg_step(&custom);
            assert(!memcmp(custom.cell, builtin.cell, TG_N));
            assert(custom.population == builtin.population);
        }
    }
}

int main(void)
{
    compare(TG_LIFE, "B3/S23");
    compare(TG_HIGH, "B36/S23");
    compare(TG_SEEDS, "B2/S");
    compare(TG_DAYNIGHT, "B3678/S34678");
    compare(TG_REPLICATOR, "B1357/S1357");
    compare(TG_MAZE, "B3/S12345");
    compare(TG_DRYLIFE, "B37/S23");
    TG state = { 0 };
    assert(tg_rule(&state, "B0/S"));
    tg_step(&state);
    assert(state.population == TG_N);
    tg_step(&state);
    assert(!state.population);
    puts("126 rule comparisons and zero-neighbor test passed");
}
