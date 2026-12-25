/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    Vector normal;
    Vector f10;
    Vector f20;
    u8 pad30[8];
    f32 f38;
    f32 f3C;
    u8 pad40[0x1C];
    u8 contacts;
    u8 pad5D;
    u8 sound;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

extern void func_0043EAF8(Moby *);
extern void func_0043E918(Moby *);
extern s32 func_0043EDB0(Moby *);
extern void func_0043F680(Moby *, Vector *, vu0_q *);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern s32 func_0043F9C8(Vars *, Vector *, vu0_q *, f32, f32);
extern void func_0043F248(Moby *, s32, vu0_q *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 sound_set_offset(s16, const Vector *);
extern Vector D_00239780;

/* Sets a vector to another one scaled to length 1; a zero vector stays zero. */
static __inline__ void set_unit(Vector *out, const Vector *v) {
    Vector r;

    r.q = v->q;
    vu0_normalize(&r.q);
    *out = r;
}

/* Moves a piece that has touched the ground less than three times and plays its sound; returns 1 when it is done. */
s32 func_0043E328(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q side;
    Vector ground;
    s32 hit, sound;

    if (vars->contacts >= 3) {
        return 1;
    }
    if (vars->contacts != 0) {
        func_0043EAF8(moby);
    } else {
        func_0043E918(moby);
    }
    hit = func_0043EDB0(moby);
    if (hit != -1) {
        set_unit(&D_00239780, &D_00239780);
        sound = -1;
        side = vu0_cross_xyz(D_00239780.q, vars->normal.q, D_00239780.q);
        func_0043F680(moby, &vars->f10, &side);
        ground.q = func_0047ACC0(moby->position, 1);
        if (func_0043F9C8(vars, &D_00239780, &ground.q, vars->f38, vars->f3C) == 0) {
            if (vars->sound != 0xFF && vars->contacts == 0) {
                sound = sound_play_moby(vars->sound, 0, moby);
            }
            func_0043F248(moby, hit, &ground.q);
        } else if (vars->sound != 0xFF) {
            sound = sound_play_moby(vars->sound, 0, moby);
        }
        if (sound != -1) {
            sound_set_offset(sound, &vars->f20);
        }
    }
    return 0;
}
