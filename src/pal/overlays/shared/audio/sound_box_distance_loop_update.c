/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* The sound of a zone: its number, the least and the most seconds between two plays, the time left and the sound that plays. */
typedef struct {
    s32 id;
    s32 min;
    s32 range;
    s32 timer;
    s32 handle;
} Vars;

typedef struct {
    u8 pad0[0x8];
    Vars *vars;
    f32 radius;
    vu0_q matrix[3];
    vu0_q position;
    vu0_q inverse[3];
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
    f32 inner;
    f32 outer;
    s32 pad8;
    s32 volume;
    s32 pad10[2];
    u8 loop;
    u8 pad19[7];
} Def;

extern vu0_q D_L00_0022CAC0[];
extern Def *sound_defs;
extern s32 vector_all_xyz_below(vu0_q, f32);
extern s32 sound_distance_volume(Def *, s32, f32, f32, f32);
extern Sound *sound_from_handle(s16);
extern s32 timer_tick_pal(s32 *);
extern s32 sound_def_play_level(s32, s32, Zone *, s32);
extern s32 sound_set_volume(s16, s32);
extern s32 rand_below_pal(s32);
extern void sound_stop_handle(s32);

static __inline__ vu0_q clamped(const vu0_q *v) {
    vu0_q out = *v;

    out = vu0_max_x(out, vu0_const_x(0xBF800000));
    out = vu0_min_x(out, vu0_const_x(0x3F800000));
    out = vu0_max_y(out, vu0_const_x(0xBF800000));
    out = vu0_min_y(out, vu0_const_x(0x3F800000));
    out = vu0_max_z(out, vu0_const_x(0xBF800000));
    out = vu0_min_z(out, vu0_const_x(0x3F800000));
    return out;
}

static __inline__ s32 sound_alive(Zone *zone, s16 handle) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != 0 && zone == sound->owner) {
        alive = sound->playing != 0;
    }
    return alive;
}

static __inline__ void sound_stop(Zone *zone, s32 *handle) {
    Sound *sound = sound_from_handle(*handle);

    if (sound != 0 && zone == sound->owner && sound->playing) {
        sound_stop_handle(*handle);
        *handle = -1;
    }
}

static __inline__ void sound_place(s16 handle, vu0_q position) {
    Sound *sound = sound_from_handle(handle);

    if (sound != 0) {
        sound->position = position;
    }
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* A vector with size in x, y and z and 0 in w. */
static __inline__ vu0_q same_xyz(f32 size) {
    vu0_q xy = vu0_quad_floats(size, size);

    return vu0_join(xy, vu0_pair_mixed(size, 0.0f));
}

/* The x, y and z of a vector. The local r is read unset: its w is whatever the register holds, and nothing uses it. */
static __inline__ vu0_q only_xyz(vu0_q v) {
    vu0_q r;

    return vu0_set_xyz(r, v);
}

/* Plays the sound of a zone while the camera is near it: from the nearest point of its box, fading with the distance. */
void sound_box_distance_loop_update(Zone *zone) {
    Vars *vars = zone->vars;
    vu0_q point;
    vu0_q local;
    vu0_q turned;
    f32 radius;
    f32 distance;
    f32 edge;
    s32 volume;
    s32 flags;
    s32 acc;

    point = vu0_sub_xyz(D_L00_0022CAC0[0], zone->position);
    point = vu0_set_w(point, vu0_w_bits(0));
    turned = vu0_turn_acc(point, zone->inverse, acc);
    local = turned;
    radius = length_of(vu0_turn_acc(only_xyz(same_xyz(zone->radius)), zone->inverse, acc));
    distance = length_of(local);
    if (distance < radius) {
        flags = 0x10;
        if (vector_all_xyz_below(turned, 1.00001f)) {
            volume = sound_defs[vars->id].volume;
        } else {
            local = clamped(&turned);
            edge = length_of(local);
            volume = sound_distance_volume(&sound_defs[vars->id], 0, distance, edge, radius);
        }
        if (sound_defs[vars->id].loop) {
            flags = 0x14;
        }
        if (!sound_alive(zone, vars->handle)) {
            if (timer_tick_pal(&vars->timer)) {
                vars->handle = sound_def_play_level(vars->id, flags, zone, volume);
                if (vars->range > 0) {
                    vars->timer = (s32)((vars->min + rand_below_pal(vars->range - vars->min)) * 50.0f);
                }
            } else {
                vars->handle = -1;
            }
        }
        if (vars->handle != -1) {
            sound_set_volume(vars->handle, volume);
            point = vu0_add_xyz(vu0_turn_self(local, zone->matrix), zone->position);
            sound_place(vars->handle, point);
        }
    } else {
        sound_stop(zone, &vars->handle);
    }
}
