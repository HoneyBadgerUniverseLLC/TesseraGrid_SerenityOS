/* SPDX-License-Identifier: MIT */
#ifndef TG_ENGINE_H
#define TG_ENGINE_H
#define TG_W 96
#define TG_H 32
#define TG_N (TG_W * TG_H)
enum { TG_LIFE,
    TG_HIGH,
    TG_BRAIN,
    TG_WIRE,
    TG_ANT,
    TG_SEEDS,
    TG_DAYNIGHT,
    TG_REPLICATOR,
    TG_MAZE,
    TG_DRYLIFE,
    TG_CUSTOM,
    TG_MODES };
typedef struct {
    unsigned char cell[TG_N], next[TG_N];
    unsigned long generation, population;
    unsigned mode, wrap, ax, ay, heading, birth, survival;
} TG;
int tg_rule(TG*, char const*);
void tg_clear(TG* g);
void tg_mode(TG* g, unsigned mode);
void tg_set(TG* g, int x, int y, unsigned state);
unsigned tg_states(const TG* g);
void tg_step(TG* g);
void tg_random(TG* g, unsigned long seed);
void tg_pattern(TG* g, unsigned pattern);
#endif
