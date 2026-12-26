/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x24 - 0x20];
    u8 *class_data;
    u8 pad28[4];
    u8 hit_slot;
    u8 pad2D[7];
    u16 mode_flags;
    u8 pad36[0x98 - 0x36];
    s32 collision;
    u8 pad9C[0xF0 - 0x9C];
    vu0_q rotation;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    void *victim;
    u8 pad40[0];
} DamageRecord;

typedef struct {
    u8 pad0[0xE0];
    s32 fE0;
    u8 padE4[4];
    s32 spline_index;
    s32 loop_sound_handle;
    f32 fF0;
    f32 fF4;
    f32 fF8;
    s32 respawn_timer;
    u8 pad100[0x10];
    s16 loop_sound_id;
    s16 break_sound_id;
    s32 sound_class;
    u8 pad118[4];
    Moby *part_moby;
    u8 pad120[0x10];
    f32 f130;
} PathBreakableVars;

extern DamageRecord hit_records[];
extern s32 current_level;
extern s32 *level_splines[];
extern s32 path_mover_update(u8 *);
extern void path_mover_advance(u8 *);
extern u8 *moby_damage_get(Moby *, s32, s32);
extern void explosion_small_spawn(u8 *, vu0_q, s32, f32, f32);
extern s32 sound_play_class_on_moby(s32, s32, u8 *, s32);
extern u8 *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern s32 sound_is_playing_on_moby(u8 *, s16);
extern s32 timer_tick(s32 *);
extern f32 math_atan2(f32, f32);
extern void moby_spawn_particles(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);

/* The quadword of its two halves. */
static __inline__ vu0_q join(vu0_q zw, vu0_q xy) {
    return pcpyld_asm(zw, xy);
}

/* Updates an object's thrown part: on its first strike it sets it off with a sound and a flash, keeps the part
 * at the object, turns it along the object's path and drives its looping effect. */
void path_mover_breakable_part_update(u8 *moby) {
    PathBreakableVars *vars = *(PathBreakableVars **)(moby + 0xAC);
    Moby *part;

    if (path_mover_update(moby)) {
        return;
    }
    part = vars->part_moby;
    if (part != 0) {
        u8 *point;

        if (part->hit_slot == 0xFF || (hit_records + part->hit_slot)->victim != part) {
            point = 0;
        } else {
            point = moby_damage_get(part, 0x800, 0);
        }
        vars->part_moby->hit_slot = 0xFF;
        if (point != 0 && moby[0x20] != 2) {
            u8 *entry;
            f32 *velocity;
            vu0_q dir;
            vu0_q xy, zw;
            vu0_q saved[2];

            moby[0x20] = 2;
            explosion_small_spawn(moby, *(vu0_q *)(moby + 0x10), -1, 5.0f, 13.0f);
            if (vars->break_sound_id >= 0) {
                sound_play_class_on_moby(vars->break_sound_id, 0, moby, vars->sound_class);
            }
            vars->part_moby->mode_flags |= 0x41;
            vars->part_moby->collision = 0;
            entry = sound_from_handle(vars->loop_sound_handle);
            if (entry != 0 && moby == *(u8 **)(entry + 0x1C) && entry[0x10] != 0) {
                sound_stop_handle(vars->loop_sound_handle);
                vars->loop_sound_handle = -1;
            }
            vars->loop_sound_handle = -1;
            vars->respawn_timer = 0xF0;
            velocity = &vars->fF0;
            xy = vu0_load_pair(velocity[0], velocity[1]);
            zw = vu0_load_pair(velocity[2], 0);
            dir = join(zw, xy);
            moby_spawn_particles(vars->part_moby, 0xFF, vu0_resize_open_in(dir, vars->f130 * (1.0f / 60.0f) * 0.6f, saved),
                          1, 0x23, 0.5f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        }
    }
    path_mover_advance(moby);
    if (vars->part_moby != 0) {
        vars->part_moby->position = *(vu0_q *)(moby + 0x10);
        vars->part_moby->rotation = *(vu0_q *)(moby + 0xF0);
    }
    if (current_level == 5 || current_level == 0x19) {
        s32 *path = level_splines[vars->spline_index];
        vu0_q *points = (vu0_q *)path;
        vu0_q first = points[1];
        vu0_q last = points[path[0]];

        *(f32 *)((u8 *)vars->part_moby + 0xF8) = math_atan2(vec_x(last) - vec_x(first), vec_y(last) - vec_y(first));
    }
    if (moby[0x20] == 2) {
        if (timer_tick(&vars->respawn_timer) && vars->fE0 == 0) {
            vars->part_moby->mode_flags &= 0xFFBE;
            vars->part_moby->collision = *(s32 *)(vars->part_moby->class_data + 0x10);
            moby[0x20] = 1;
        }
    }
    if (moby[0x20] != 0 && moby[0x20] != 2) {
        if (vars->loop_sound_id >= 0) {
            if (!sound_is_playing_on_moby(moby, vars->loop_sound_handle)) {
                vars->loop_sound_handle = sound_play_class_on_moby(vars->loop_sound_id, 4, moby, vars->sound_class);
            }
        }
    }
}
