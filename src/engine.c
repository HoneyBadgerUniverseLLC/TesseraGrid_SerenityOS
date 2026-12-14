/* SPDX-License-Identifier: MIT */
#include "engine.h"
#include <string.h>
unsigned tg_states(const TG* g)
{
    return g->mode == TG_WIRE ? 4 : g->mode == TG_BRAIN ? 3
                                                        : 2;
}
int tg_rule(TG* g, char const* text)
{
    unsigned masks[2] = { 0, 0 };
    for (int part = 0; part < 2; part++) {
        if (part && *text++ != '/')
            return 0;
        if (*text++ != (part ? 'S' : 'B'))
            return 0;
        while (*text >= '0' && *text <= '8') {
            unsigned flag = 1u << (*text++ - '0');
            if (masks[part] & flag)
                return 0;
            masks[part] |= flag;
        }
    }
    if (*text)
        return 0;
    g->birth = masks[0];
    g->survival = masks[1];
    g->mode = TG_CUSTOM;
    for (int i = 0; i < TG_N; i++)
        if (g->cell[i])
            g->cell[i] = 1;
    g->generation = 0;
    return 1;
}
void tg_clear(TG* g)
{
    memset(g->cell, 0, TG_N);
    memset(g->next, 0, TG_N);
    g->generation = g->population = 0;
    g->ax = TG_W / 2;
    g->ay = TG_H / 2;
    g->heading = 0;
}
void tg_mode(TG* g, unsigned m)
{
    if (m < TG_MODES) {
        g->mode = m;
        tg_clear(g);
    }
}
void tg_set(TG* g, int x, int y, unsigned v)
{
    unsigned char* p;
    if (x < 0 || x >= TG_W || y < 0 || y >= TG_H || v >= tg_states(g))
        return;
    p = &g->cell[y * TG_W + x];
    if (!*p && v)
        ++g->population;
    if (*p && !v)
        --g->population;
    *p = (unsigned char)v;
}
static unsigned get(const TG* g, int x, int y)
{
    if (g->wrap) {
        if (x < 0)
            x = TG_W - 1;
        else if (x >= TG_W)
            x = 0;
        if (y < 0)
            y = TG_H - 1;
        else if (y >= TG_H)
            y = 0;
    } else if (x < 0 || x >= TG_W || y < 0 || y >= TG_H)
        return 0;
    return g->cell[y * TG_W + x];
}
void tg_step(TG* g)
{
    int x, y, dx, dy;
    unsigned n, s, v, target;
    unsigned long pop = 0;
    if (g->mode == TG_ANT) {
        s = g->cell[g->ay * TG_W + g->ax];
        g->heading = (g->heading + (s ? 3 : 1)) & 3;
        tg_set(g, g->ax, g->ay, !s);
        if (g->heading == 0)
            g->ay = (g->ay + TG_H - 1) % TG_H;
        if (g->heading == 1)
            g->ax = (g->ax + 1) % TG_W;
        if (g->heading == 2)
            g->ay = (g->ay + 1) % TG_H;
        if (g->heading == 3)
            g->ax = (g->ax + TG_W - 1) % TG_W;
        ++g->generation;
        return;
    }
    target = g->mode == TG_WIRE ? 2 : 1;
    for (y = 0; y < TG_H; y++)
        for (x = 0; x < TG_W; x++) {
            n = 0;
            s = g->cell[y * TG_W + x];
            for (dy = -1; dy <= 1; dy++)
                for (dx = -1; dx <= 1; dx++)
                    if (dx || dy)
                        n += (get(g, x + dx, y + dy) == target);
            if (g->mode == TG_WIRE)
                v = s == 2 ? 3 : s == 3            ? 1
                    : s == 1 && (n == 1 || n == 2) ? 2
                                                   : s;
            else if (g->mode == TG_BRAIN)
                v = s == 1 ? 2 : s == 2 ? 0
                    : n == 2            ? 1
                                        : 0;
            else if (g->mode == TG_CUSTOM)
                v = ((s ? g->survival : g->birth) >> n) & 1;
            else if (g->mode == TG_SEEDS)
                v = !s && n == 2;
            else if (g->mode == TG_DAYNIGHT)
                v = n == 3 || n >= 6 || (s && n == 4);
            else if (g->mode == TG_REPLICATOR)
                v = n % 2;
            else if (g->mode == TG_MAZE)
                v = s ? (n >= 1 && n <= 5) : n == 3;
            else if (g->mode == TG_DRYLIFE)
                v = s ? (n == 2 || n == 3) : (n == 3 || n == 7);
            else
                v = s ? (n == 2 || n == 3) : (n == 3 || (g->mode == TG_HIGH && n == 6));
            g->next[y * TG_W + x] = (unsigned char)v;
            if (v)
                ++pop;
        }
    memcpy(g->cell, g->next, TG_N);
    g->population = pop;
    ++g->generation;
}

static unsigned random_byte(unsigned long* seed)
{
    *seed = (1664525UL * *seed + 1013904223UL) & 0xffffffffUL;
    return (unsigned)(*seed >> 24);
}

// Keep loops separated even across wrapping edges. Cutting the corners
// leaves exactly two neighbors per wire cell, so pulses keep circulating.
static void random_circuits(TG* g, unsigned long seed)
{
    for (int row = 0; row < TG_H; row += 16) {
        for (int col = 0; col < TG_W; col += 16) {
            int w = 6 + random_byte(&seed) % 9;
            int h = 6 + random_byte(&seed) % 9;
            int left = col + 1 + random_byte(&seed) % (15 - w);
            int top = row + 1 + random_byte(&seed) % (15 - h);
            int right = left + w - 1;
            int bottom = top + h - 1;
            for (int x = left + 1; x < right; ++x) {
                tg_set(g, x, top, 1);
                tg_set(g, x, bottom, 1);
            }
            for (int y = top + 1; y < bottom; ++y) {
                tg_set(g, left, y, 1);
                tg_set(g, right, y, 1);
            }
            int head = left + 2 + random_byte(&seed) % (w - 4);
            int side = random_byte(&seed) & 1 ? top : bottom;
            int direction = random_byte(&seed) & 1 ? 1 : -1;
            tg_set(g, head, side, 2);
            tg_set(g, head - direction, side, 3);
        }
    }
}

void tg_random(TG* g, unsigned long seed)
{
    int x, y;
    tg_clear(g);
    if (g->mode == TG_WIRE) {
        random_circuits(g, seed);
        return;
    }
    if (!seed)
        seed = 1;
    for (y = 0; y < TG_H; y++)
        for (x = 0; x < TG_W; x++) {
            if (random_byte(&seed) < 64)
                tg_set(g, x, y, 1);
        }
}
void tg_pattern(TG* g, unsigned p)
{
    int x = TG_W / 2, y = TG_H / 2, i, j;
    tg_clear(g);
    if (p == 3) {
        tg_mode(g, TG_WIRE);
        for (i = -8; i <= 8; i++) {
            j = 8 - (i < 0 ? -i : i);
            tg_set(g, x + i, y + j, 1);
            tg_set(g, x + i, y - j, 1);
        }
        tg_set(g, x - 8, y, 2);
        tg_set(g, x - 7, y + 1, 3);
        return;
    }
    if (g->mode != TG_LIFE && g->mode != TG_HIGH)
        tg_mode(g, TG_LIFE);
    if (p == 0) {
        tg_set(g, x, y - 1, 1);
        tg_set(g, x + 1, y, 1);
        tg_set(g, x - 1, y + 1, 1);
        tg_set(g, x, y + 1, 1);
        tg_set(g, x + 1, y + 1, 1);
    } else if (p == 1) {
        for (i = -1; i <= 1; i++)
            tg_set(g, x + i, y, 1);
    } else {
        tg_set(g, x, y, 1);
        tg_set(g, x + 1, y, 1);
        tg_set(g, x, y + 1, 1);
        tg_set(g, x + 1, y + 1, 1);
    }
}
