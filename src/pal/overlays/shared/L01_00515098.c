/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Class;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class;
    u8 pad28[4];
    u8 hit;
    u8 pad2D[7];
    u16 flags;
    u8 pad36[0x98 - 0x36];
    s32 f98;
    u8 pad9C[0x10];
    struct Vars *vars;
    u8 padB0[0x40];
    vu0_q angle;
} Moby;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *moby;
} Sound;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_q points[1];
} Path;

typedef struct Vars {
    u8 pad0[0xE0];
    s32 locked;
    u8 padE4[4];
    s32 path;
    s32 sound;
    f32 direction[3];
    s32 timer;
    u8 pad100[0x110 - 0x100];
    s16 loopSound;
    s16 startSound;
    s32 bank;
    u8 pad118[4];
    Moby *door;
    u8 pad120[0x10];
    f32 speed;
} Vars;

extern HitSlot hit_records[];
extern Path *D_00297780[];
extern s32 current_level[1];
extern s32 func_00453CE8(s32 *);
extern f32 func_00454208(f32, f32);
extern Sound *sound_from_handle(s16);
extern u8 *moby_damage_get(Moby *, s32, s32);
extern void func_004780F0(Moby *, vu0_q, f32, f32, s32);
extern void func_0047BFE0(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_004E28D8(Moby *, s16);
extern void sound_stop_handle(s32);
extern s32 func_004E2F98(s32, s32, Moby *, s32);
extern s32 func_L01_00515408(Moby *);
extern void func_L01_005159B0(Moby *);

static __inline__ u8 *struck(Moby *moby, s32 mask, s32 keep) {
    if (moby->hit == 0xFF || (hit_records + moby->hit)->moby != moby) {
        return 0;
    }
    return moby_damage_get(moby, mask, keep);
}

/* Two pairs of words as a quadword. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A point of three words. */
static __inline__ vu0_q load_point(const f32 *p) {
    return join(vu0_load_pair(p[0], p[1]), vu0_load_pair(p[2], 0));
}

/* The door's update: breaks when it is hit, comes back after its timer, and keeps its hum playing. */
void func_L01_00515098(Moby *moby) {
    Vars *vars = moby->vars;

    if (func_L01_00515408(moby) != 0) {
        return;
    }
    if (vars->door != 0) {
        Sound *sound;
        vu0_q saved[2];
        u8 *hit = struck(vars->door, 0x800, 0);

        vars->door->hit = 0xFF;
        if (hit != 0 && moby->state != 2) {
            moby->state = 2;
            func_004780F0(moby, moby->position, 5.0f, 13.0f, -1);
            if (vars->startSound >= 0) {
                func_004E2F98(vars->startSound, 0, moby, vars->bank);
            }
            vars->door->flags |= 0x41;
            vars->door->f98 = 0;
            sound = sound_from_handle(vars->sound);
            if (sound != 0 && moby == sound->moby && sound->f10) {
                sound_stop_handle(vars->sound);
                vars->sound = -1;
            }
            vars->sound = -1;
            vars->timer = 200;
            func_0047BFE0(vars->door, 0xFF, vu0_resize_open_in(load_point(vars->direction), vars->speed * 0.020000001f * 0.6f, saved), 1, 0x23, 0.5f,
                          3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        }
    }
    func_L01_005159B0(moby);
    if (vars->door != 0) {
        vars->door->position = moby->position;
        vars->door->angle = moby->angle;
    }
    if (current_level[0] == 5 || current_level[0] == 25) {
        Path *path = D_00297780[vars->path];
        vu0_q from = path->points[0];
        vu0_q to = (&path->points[path->count])[-1];

        ((f32 *)&vars->door->angle)[2] = func_00454208(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
    }
    if (moby->state == 2 && func_00453CE8(&vars->timer) && vars->locked == 0) {
        vars->door->flags &= 0xFFBE;
        vars->door->f98 = vars->door->class->f10;
        moby->state = 1;
    }
    if (moby->state != 0 && moby->state != 2 && vars->loopSound >= 0) {
        if (func_004E28D8(moby, vars->sound) == 0) {
            vars->sound = func_004E2F98(vars->loopSound, 4, moby, vars->bank);
        }
    }
}
