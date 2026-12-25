/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct Target {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x24 - 0x20];
    u8 *f24;
    u8 pad28[4];
    u8 f2C;
    u8 pad2D[7];
    u16 f34;
    u8 pad36[0x98 - 0x36];
    s32 f98;
    u8 pad9C[0xF0 - 0x9C];
    vu0_q fF0;
} Target;

typedef struct {
    u8 pad0[0x3C];
    void *f3C;
    u8 pad40[0];
} Slot;

typedef struct {
    u8 pad0[0xE0];
    s32 fE0;
    u8 padE4[4];
    s32 fE8;
    s32 fEC;
    f32 fF0;
    f32 fF4;
    f32 fF8;
    s32 fFC;
    u8 pad100[0x10];
    s16 f110;
    s16 f112;
    s32 f114;
    u8 pad118[4];
    Target *f11C;
    u8 pad120[0x10];
    f32 f130;
} Vars;

extern Slot hit_records[];
extern s32 current_level;
extern s32 *level_splines[];
extern s32 func_L01_005131E8(u8 *);
extern void func_L01_00513790(u8 *);
extern u8 *moby_damage_get(Target *, s32, s32);
extern void func_004777C8(u8 *, vu0_q, s32, f32, f32);
extern s32 sound_play_class_on_moby(s32, s32, u8 *, s32);
extern u8 *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern s32 sound_is_playing_on_moby(u8 *, s16);
extern s32 timer_tick(s32 *);
extern f32 math_atan2(f32, f32);
extern void func_0047B6A8(Target *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);

/* The quadword of its two halves. */
static __inline__ vu0_q join(vu0_q zw, vu0_q xy) {
    return pcpyld_asm(zw, xy);
}

/* Updates an object's thrown part: on its first strike it sets it off with a sound and a flash, keeps the part
 * at the object, turns it along the object's path and drives its looping effect. */
void func_L01_00512E78(u8 *moby) {
    Vars *vars = *(Vars **)(moby + 0xAC);
    Target *part;

    if (func_L01_005131E8(moby)) {
        return;
    }
    part = vars->f11C;
    if (part != 0) {
        u8 *point;

        if (part->f2C == 0xFF || (hit_records + part->f2C)->f3C != part) {
            point = 0;
        } else {
            point = moby_damage_get(part, 0x800, 0);
        }
        vars->f11C->f2C = 0xFF;
        if (point != 0 && moby[0x20] != 2) {
            u8 *entry;
            f32 *velocity;
            vu0_q dir;
            vu0_q xy, zw;
            vu0_q saved[2];

            moby[0x20] = 2;
            func_004777C8(moby, *(vu0_q *)(moby + 0x10), -1, 5.0f, 13.0f);
            if (vars->f112 >= 0) {
                sound_play_class_on_moby(vars->f112, 0, moby, vars->f114);
            }
            vars->f11C->f34 |= 0x41;
            vars->f11C->f98 = 0;
            entry = sound_from_handle(vars->fEC);
            if (entry != 0 && moby == *(u8 **)(entry + 0x1C) && entry[0x10] != 0) {
                sound_stop_handle(vars->fEC);
                vars->fEC = -1;
            }
            vars->fEC = -1;
            vars->fFC = 0xF0;
            velocity = &vars->fF0;
            xy = vu0_load_pair(velocity[0], velocity[1]);
            zw = vu0_load_pair(velocity[2], 0);
            dir = join(zw, xy);
            func_0047B6A8(vars->f11C, 0xFF, vu0_resize_open_in(dir, vars->f130 * (1.0f / 60.0f) * 0.6f, saved),
                          1, 0x23, 0.5f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        }
    }
    func_L01_00513790(moby);
    if (vars->f11C != 0) {
        vars->f11C->f10 = *(vu0_q *)(moby + 0x10);
        vars->f11C->fF0 = *(vu0_q *)(moby + 0xF0);
    }
    if (current_level == 5 || current_level == 0x19) {
        s32 *path = level_splines[vars->fE8];
        vu0_q *points = (vu0_q *)path;
        vu0_q first = points[1];
        vu0_q last = points[path[0]];

        *(f32 *)((u8 *)vars->f11C + 0xF8) = math_atan2(vec_x(last) - vec_x(first), vec_y(last) - vec_y(first));
    }
    if (moby[0x20] == 2) {
        if (timer_tick(&vars->fFC) && vars->fE0 == 0) {
            vars->f11C->f34 &= 0xFFBE;
            vars->f11C->f98 = *(s32 *)(vars->f11C->f24 + 0x10);
            moby[0x20] = 1;
        }
    }
    if (moby[0x20] != 0 && moby[0x20] != 2) {
        if (vars->f110 >= 0) {
            if (!sound_is_playing_on_moby(moby, vars->fEC)) {
                vars->fEC = sound_play_class_on_moby(vars->f110, 4, moby, vars->f114);
            }
        }
    }
}
