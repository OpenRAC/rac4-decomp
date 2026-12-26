/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    s32 sound;
    s32 min;
    s32 range;
    s32 timer;
    s32 handle;
} Vars;

typedef struct {
    u8 pad0[0x8];
    Vars *vars;
    u8 pad0C[0x34];
    vu0_q position;
    vu0_q matrix[4];
} Zone;

typedef struct {
    u8 pad0[0x10];
    u8 playing;
    u8 pad11[0x2F];
    Zone *owner;
    u8 pad44[0x10];
    s32 flags;
} Sound;

extern vu0_q D_L00_0022CAC0[];
extern u8 *sound_defs;
extern s32 vector_all_xyz_below(vu0_q, f32);
extern Sound *sound_from_handle(s16);
extern s32 timer_tick_pal(s32 *);
extern s32 sound_def_play_level(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 rand_below_pal(s32);
extern void sound_stop_handle(s32);

static __inline__ s32 sound_alive(Zone *zone, s16 handle) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);
    if (sound != 0 && zone == sound->owner) {
        if (sound->playing) {
            alive = 1;
        }
    }
    return alive;
}

/* Keeps the looping sound of a box zone playing while the camera is inside the box, and stops it
 * once the camera leaves. */
void sound_box_loop_update(Zone *zone) {
    Vars *vars = zone->vars;
    s32 flags = 0x19;
    vu0_q local = vu0_sub_xyz(D_L00_0022CAC0[0], zone->position);
    local = vu0_set_w(local, vu0_w_bits(0));
    local = vu0_turn(local, zone->matrix);
    if (vector_all_xyz_below(local, 1.00001001f)) {
        if (sound_defs[vars->sound * 32 + 0x18]) {
            flags |= 4;
        }
        if (!sound_alive(zone, vars->handle)) {
            if (timer_tick_pal(&vars->timer)) {
                vars->handle = sound_def_play_level(vars->sound, flags, (s32)zone, 0x400);
                if (vars->range > 0) {
                    vars->timer = (s32)((vars->min + rand_below_pal(vars->range - vars->min)) * 50.0f);
                }
            } else {
                vars->handle = -1;
            }
        } else {
            Sound *sound = sound_from_handle(vars->handle);
            if (sound != 0) {
                sound->flags = flags;
            }
        }
    } else {
        Sound *sound = sound_from_handle(vars->handle);
        if (sound != 0 && zone == sound->owner && sound->playing) {
            sound_stop_handle(vars->handle);
            vars->handle = -1;
        }
    }
}
