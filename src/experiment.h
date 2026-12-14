// SPDX-License-Identifier: MIT
#pragma once
#include "snapshot.h"

static char const* const models[] = { "Conway's Life", "HighLife", "Brian's Brain", "Wireworld", "Langton's Ant", "Seeds", "Day & Night", "Replicator", "Maze", "DryLife", "Custom" };
static char const* const rules[] = { "B3/S23", "B36/S23", "Two firing neighbors", "Conductor / head / tail", "Turn right / left", "B2/S", "B3678/S34678", "B1357/S1357", "B3/S12345", "B37/S23", "Custom" };
static char const* const names[] = { "Glider", "Blinker", "Block", "R-pentomino", "Acorn", "Diehard", "Pulsar", "HighLife replicator", "Lightweight spaceship", "Gosper glider gun" };
static char const* const shapes[] = {
    ".O./..O/OOO", "OOO", "OO/OO", ".OO/OO./.O.", ".O...../...O.../OO..OOO", "......O./OO....../.O...OOO",
    "..OOO...OOO../............./O....O.O....O/O....O.O....O/O....O.O....O/..OOO...OOO../............./..OOO...OOO../O....O.O....O/O....O.O....O/O....O.O....O/............./..OOO...OOO..",
    "..OOO/.O..O/O...O/O..O./OOO..", ".O..O/O..../O...O/OOOO.",
    "........................O.........../......................O.O.........../............OO......OO............OO/...........O...O....OO............OO/OO........O.....O...OO............../OO........O...O.OO....O.O.........../..........O.....O.......O.........../...........O...O..................../............OO......................"
};
static void stamp(TG* g, unsigned index, int cx, int cy, unsigned rotation, int mirror)
{
    char const* shape = shapes[index];
    int w = 0, h = 1;
    while (shape[w] && shape[w] != '/')
        ++w;
    for (char const* p = shape; *p; ++p)
        if (*p == '/')
            ++h;
    int x = 0, y = 0;
    for (char const* p = shape; *p; ++p) {
        if (*p == '/') {
            x = 0;
            ++y;
            continue;
        }
        int a = (mirror ? w - 1 - x : x) - w / 2, b = y - h / 2;
        for (unsigned i = 0; i < rotation; i++) {
            int t = a;
            a = -b;
            b = t;
        }
        if (*p == 'O')
            tg_set(g, cx + a, cy + b, 1);
        ++x;
    }
}
static void start_model(TG* g, unsigned mode)
{
    tg_mode(g, mode);
    if (mode == TG_WIRE)
        tg_pattern(g, 3);
    else if (mode == TG_LIFE || mode == TG_HIGH)
        stamp(g, mode == TG_HIGH ? 7 : 0, TG_W / 2, TG_H / 2, 0, 0);
    else if (mode != TG_ANT)
        tg_random(g, 123);
}
static int export_data(const TG* g, char const* path, int image)
{
    FILE* f = fopen(path, "wb");
    if (!f)
        return 0;
    if (image) {
        fprintf(f, "P3\n%d %d\n255\n", TG_W, TG_H);
        char const* colors[] = { "25 34 46", "98 224 179", "76 165 255", "250 110 82" };
        for (int i = 0; i < TG_N; i++)
            fprintf(f, "%s\n", g->mode == TG_ANT && (unsigned)i == g->ay * TG_W + g->ax ? "255 195 40" : colors[g->cell[i]]);
    } else {
        TG copy = *g;
        fprintf(f, "generation,nonzero_cells\n");
        for (int i = 0; i <= 500; i++) {
            fprintf(f, "%lu,%lu\n", copy.generation, copy.population);
            tg_step(&copy);
        }
    }
    int ok = !ferror(f);
    return !fclose(f) && ok;
}
