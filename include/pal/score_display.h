#ifndef PAL_SCORE_DISPLAY_H
#define PAL_SCORE_DISPLAY_H

#include "common.h"

typedef struct {
    u8 pad0[0xFA];
    u8 slot_teams[10];
    u8 x104[10];
    u8 pad10E[0x1A9 - 0x10E];
    u8 game_mode;
} Net;

typedef struct {
    u8 pad0[0x19];
    u8 x19;
    u8 x1A;
    u8 pad1B[0x1D - 0x1B];
    u8 x1D;
    u8 pad1E[0x22 - 0x1E];
    s8 team_play;
    u8 pad23[0x32 - 0x23];
    s8 x32;
} Opts;

typedef struct {
    s32 time_limit;
    s32 start_time;
    u8 pad8[0x4CC - 0x8];
    f32 slot_points[10];
} Score;

typedef struct {
    u8 b;
    u8 pad1[15];
} Cell;

typedef struct {
    Cell e[10];
    u8 x[10];
} Grid;

typedef struct {
    u8 pad0[0x2F14];
    s32 team;
} Pl;

extern Net *D_0021E070;
extern Opts *D_0021E078;
extern s32 D_001723F8[];
extern Grid D_001729E3;

static inline s32 score_time_remaining(Score *state)
{
    s32 remaining = state->time_limit - (D_001723F8[0] - state->start_time);
    if (remaining < 0) {
        remaining = 0;
    }
    return remaining;
}

static inline s32 score_slot_points(Score *state, s32 slot)
{
    return (s32)state->slot_points[slot];
}

#endif
