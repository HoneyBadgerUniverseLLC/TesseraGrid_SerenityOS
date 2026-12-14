// SPDX-License-Identifier: MIT
#pragma once
#include "engine.h"
#include <stdio.h>
#include <string.h>

static int save_board(const TG* g, char const* path, char const* temporary)
{
    FILE* f = fopen(temporary, "wb");
    if (!f)
        return 0;
    int ok = fprintf(f, "TG1 %u %u %u %u %u %lu %u %u\n", g->mode, g->wrap, g->ax, g->ay, g->heading, g->generation, g->birth, g->survival) > 0
        && fwrite(g->cell, 1, TG_N, f) == TG_N;
    if (fclose(f) || !ok || rename(temporary, path)) {
        remove(temporary);
        return 0;
    }
    return 1;
}

static int load_board(TG* g, char const* path)
{
    FILE* f = fopen(path, "rb");
    if (!f)
        return 0;
    TG copy;
    memset(&copy, 0, sizeof(copy));
    char line[96];
    char end;
    int ok = fgets(line, sizeof(line), f)
        && sscanf(line, "TG1 %2u %1u %2u %2u %1u %20lu %3u %3u%c", &copy.mode, &copy.wrap, &copy.ax, &copy.ay, &copy.heading, &copy.generation, &copy.birth, &copy.survival, &end) == 9 && copy.birth < 512 && copy.survival < 512
        && end == '\n' && copy.mode < TG_MODES && copy.wrap <= 1 && copy.ax < TG_W && copy.ay < TG_H && copy.heading < 4
        && fread(copy.cell, 1, TG_N, f) == TG_N && fgetc(f) == EOF && !ferror(f);
    fclose(f);
    if (!ok)
        return 0;
    for (int i = 0; i < TG_N; ++i) {
        if (copy.cell[i] >= tg_states(&copy))
            return 0;
        copy.population += copy.cell[i] != 0;
    }
    *g = copy;
    return 1;
}
