/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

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
    s32 extent;
    vu0_q inverse[3];
    vu0_q position;
    vu0_q matrix[3];
} Zone;

typedef struct {
    u8 pad0[0x10];
    u8 playing;
    u8 pad11[0xF];
    vu0_q position;
    u8 pad30[0x10];
    Zone *owner;
} Sound;

typedef struct {
    u8 pad0[0xC];
    s32 volume;
    u8 pad10[0x8];
    u8 looping;
    u8 pad19[0x7];
} SoundDef;

extern vu0_q camera_position_l00_menu[];
extern SoundDef *sound_defs;
extern s32 vector_all_xyz_below(vu0_q, f32);
extern s32 sound_distance_volume(const void *, s32, f32, f32, f32);
extern Sound *sound_from_handle(s16);
extern s32 timer_tick(s32 *);
extern s32 sound_def_play_level(s32, s32, void *, s32);
extern s32 sound_set_volume(s16, s32);
extern s32 rand_below(s32);
extern void sound_stop_handle(s32);

/* The vector (x, x, x, 0). */
static __inline__ vu0_q cube(s32 x) {
    vu0_q xy = vu0_quad_words(x, x);
    vu0_q zw = vu0_quad_words(x, 0);

    return vu0_join(xy, zw);
}

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Whether the sound of a handle still belongs to the zone and plays. */
static __inline__ s32 sound_alive(Zone *zone, s16 handle) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);
    if (sound != 0 && zone == sound->owner) {
        alive = sound->playing != 0;
    }
    return alive;
}

/* Plays the looping sound of a box zone with a volume that falls with the camera's distance from the box,
 * placed at the nearest point of the box (offset then holds that point in the world), and stops it once the camera is outside the box's bounding radius.
 * extent is read before it is set, as on the disc: only its w is left. */
void sound_box_distance_loop_update(Zone *zone) {
    Vars *vars = zone->vars;
    vu0_q offset = vu0_sub_xyz(camera_position_l00_menu[0], zone->position);
    vu0_q extent;
    vu0_q nearest;
    vu0_q local;
    f32 reach;
    f32 distance;
    s32 acc;

    offset = vu0_set_w(offset, vu0_w_bits(0));
    local = vu0_turn_acc(offset, zone->matrix, acc);
    extent = vu0_set_xyz(extent, cube(zone->extent));
    nearest = local;
    reach = length(vu0_turn_acc(extent, zone->matrix, acc));
    distance = length(nearest);
    if (distance < reach) {
        s32 flags = 0x10;
        s32 volume;

        if (vector_all_xyz_below(local, 1.00001001f)) {
            volume = sound_defs[vars->sound].volume;
        } else {
            f32 closest;

            nearest = vu0_max_x(local, vu0_const_x(0xBF800000));
            nearest = vu0_min_x(nearest, vu0_const_x(0x3F800000));
            nearest = vu0_max_y(nearest, vu0_const_x(0xBF800000));
            nearest = vu0_min_y(nearest, vu0_const_x(0x3F800000));
            nearest = vu0_max_z(nearest, vu0_const_x(0xBF800000));
            nearest = vu0_min_z(nearest, vu0_const_x(0x3F800000));
            closest = length(nearest);
            volume = sound_distance_volume(&sound_defs[vars->sound], 0, distance, closest, reach);
        }
        if (sound_defs[vars->sound].looping) {
            flags = 0x14;
        }
        if (!sound_alive(zone, vars->handle)) {
            if (timer_tick(&vars->timer)) {
                vars->handle = sound_def_play_level(vars->sound, flags, zone, volume);
                if (vars->range > 0) {
                    vars->timer = (s32)((vars->min + rand_below(vars->range - vars->min)) * 60.0f);
                }
            } else {
                vars->handle = -1;
            }
        }
        if (vars->handle != -1) {
            Sound *sound;

            sound_set_volume(vars->handle, volume);
            offset = vu0_add_xyz(vu0_turn_self(nearest, zone->inverse), zone->position);
            sound = sound_from_handle(vars->handle);
            if (sound != 0) {
                sound->position = offset;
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
