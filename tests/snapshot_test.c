// SPDX-License-Identifier: MIT
#include "../src/snapshot.h"
#include <assert.h>
int main(void)
{
    TG a = { 0 }, b = { 0 };
    for (unsigned i = 0; i < TG_MODES; i++) {
        tg_mode(&a, i);
        a.wrap = 1;
        tg_random(&a, 42);
        tg_step(&a);
        assert(save_board(&a, "board", "stage"));
        assert(load_board(&b, "board"));
        tg_step(&a);
        tg_step(&b);
        assert(!memcmp(&a, &b, sizeof a));
        TG before = b;
        a.cell[5] = 255;
        assert(save_board(&a, "board", "stage"));
        assert(!load_board(&b, "board"));
        assert(!memcmp(&before, &b, sizeof b));
    }
    remove("board");
    puts("Snapshot tests passed");
}
