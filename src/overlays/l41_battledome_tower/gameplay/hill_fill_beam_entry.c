/* cflags: -mvu0-use-vf0-vf2 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef union {
    s32 word;
    s16 half;
} Head;

typedef struct {
    Head f0;
    s32 f4;
    s32 f8;
    s16 fC;
    s16 fE;
    f32 f10[3];
    f32 f1C;
    f32 f20[3];
    f32 f2C;
} BeamStreak;

typedef struct {
    s32 f0;
    s32 f4;
    f32 f8;
    f32 fC;
    vu0_q f10;
    vu0_q f20;
} Beam;

typedef struct {
    vu0_q dir;
    u8 pad10[0x20];
    vu0_q pos;
    u8 pad40[0x40];
} Spot;

typedef struct {
    u8 pad0[0x5C];
    s32 f5C;
    u8 pad60[0x10];
    f32 f70;
    f32 f74;
    u8 pad78[6];
    u8 f7E;
    u8 pad7F;
    s32 cuboid_index;
} HillVars;

typedef struct {
    u8 pad0[0xAC];
    HillVars *pvars;
} Moby;

Moby *hill_moby = 0;
extern Spot *level_cuboids;
extern void fill_words(void *, s32, s32);

/* The offset from one place back to another. */
static __inline__ vu0_q back(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* Writes the upright beam at the place the object stands for, with one streak behind it, and clears the entry after
 * them. Returns 0 if there is no object or no place. */
s32 hill_fill_beam_entry(void *out) {
    HillVars *vars;
    Spot *spot;
    Beam *beam;
    BeamStreak *streak, *next;
    vu0_q up[1];
    f32 height;

    if (hill_moby == 0 || (vars = hill_moby->pvars)->cuboid_index < 0) {
        return 0;
    }
    spot = &level_cuboids[vars->cuboid_index];
    beam = out;
    beam->f0 = 1;
    beam->f4 = 1;
    next = (BeamStreak *)(beam + 1);
    height = vu0_lane_z(spot->pos) - 1.5f;
    beam->f8 = height;
    if (vars->f70 == 4.0f) {
        beam->fC = 4.0f;
    } else {
        f32 rest = (4.0f - vars->f70) * 0.5f;

        beam->fC = 4.0f - rest;
        beam->f8 = height + rest;
    }
    up[0] = vu0_rotated_axis();
    beam->f10 = up[0];
    beam->f20 = vu0_neg_xyz(up[0]);
    streak = next++;
    streak->f0.word = 0;
    streak->f0.half = 1;
    streak->fC = 0;
    streak->fE = 0;
    if (vars->f7E != 0) {
        streak->f4 = vars->f5C;
        *(vu0_q *)streak->f10 = spot->pos;
        streak->f1C = vars->f74;
        *(vu0_q *)streak->f20 = spot->pos;
        streak->f2C = vars->f74;
    } else {
        streak->f4 = 0;
        *(vu0_q *)streak->f10 = vu0_add_xyz(spot->pos, spot->dir);
        streak->f1C = vars->f74;
        *(vu0_q *)streak->f20 = back(spot->dir, spot->pos);
        streak->f2C = vars->f74;
    }
    streak->f8 = streak->f4;
    fill_words(next, 0, 0x30);
    return 1;
}
