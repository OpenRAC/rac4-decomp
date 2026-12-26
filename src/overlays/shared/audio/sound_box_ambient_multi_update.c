/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 ids[4];
    s32 min;
    s32 range;
    s32 timer;
    s32 near;
    s32 far;
    s32 which;
    s32 pad28;
    s32 pending;
} Vars;

typedef struct {
    u8 pad0[0x8];
    Vars *vars;
    u8 pad0C[4];
    vu0_q matrix[3];
    vu0_q position;
    vu0_q inverse[4];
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

extern vu0_q camera_position_l00_menu[];
extern Def *sound_defs;
extern s32 vector_any_xyz_above(vu0_q, f32);
extern s32 vector_any_component_below(vu0_q, f32);
extern Sound *sound_from_handle(s16);
extern s32 timer_tick(s32 *);
extern s32 sound_def_play_level(s32, s32, Zone *, s32);
extern void sound_set_volume(s16, s32);
extern s32 rand_below(s32);
extern void sound_stop_handle(s32);

static __inline__ vu0_q max_x(vu0_q v, vu0_q x) {
    __asm__("vmaxx.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q max_y(vu0_q v, vu0_q x) {
    __asm__("vmaxx.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q min_x(vu0_q v, vu0_q x) {
    __asm__("vminix.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q min_y(vu0_q v, vu0_q x) {
    __asm__("vminix.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q min_z(vu0_q v, vu0_q x) {
    __asm__("vminix.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q clamped(const vu0_q *v) {
    vu0_q out = *v;
    out = max_x(out, vu0_const_x(0xBF800000));
    out = min_x(out, vu0_const_x(0x3F800000));
    out = max_y(out, vu0_const_x(0xBF800000));
    out = min_y(out, vu0_const_x(0x3F800000));
    out = max_z(out, vu0_const_x(0xBF800000));
    out = min_z(out, vu0_const_x(0x3F800000));
    return out;
}

static __inline__ s32 outside_box(vu0_q v) {
    s32 outside = 0;
    if (vector_any_xyz_above(v, 1.0f) || vector_any_component_below(v, -1.0f)) {
        outside = 1;
    }
    return outside;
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

static __inline__ void sound_place(s16 handle, vu0_q *position) {
    Sound *sound = sound_from_handle(handle);
    if (sound != 0) {
        sound->position = *position;
    }
}

/* square root of the x lane; the sum and the root stay on the stack */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Plays the sounds of a box-shaped ambient zone from the camera's place: the near one inside the box,
 * a mix of both just outside it, and neither beyond their range. */
void sound_box_ambient_multi_update(Zone *zone) {
    Vars *vars = zone->vars;
    vu0_q local;
    vu0_q point;
    Def *def;
    Def *range;
    f32 ratio;
    f32 distance;
    s32 flags;
    s32 inside;
    vu0_q turned;
    u8 outside;
    s32 mix;
    s32 volume;

    if (vars->pending != -1) {
        sound_stop(zone, &vars->near);
        sound_stop(zone, &vars->far);
        {
            s32 pending = vars->pending;
            vars->pending = -1;
            vars->which = pending;
        }
    }
    local = vu0_sub_xyz(camera_position_l00_menu[0], zone->position);
    inside = 1;
    local = vu0_set_w(local, vu0_w_bits(0));
    turned = vu0_turn(local, zone->inverse);
    local = turned;
    outside = outside_box(local);
    if (outside) {
        local = clamped(&turned);
        inside = 0;
    }
    def = (Def *)(vars->ids[vars->which] * 32 + (u32)sound_defs);
    flags = 0;
    if (def->loop) {
        flags |= 4;
    }
    if (inside == 1) {
        sound_stop(zone, &vars->near);
        vars->near = -1;
        if (vars->far == -1 || !sound_alive(zone, vars->far)) {
            if (timer_tick(&vars->timer)) {
                vars->far = sound_def_play_level(vars->ids[vars->which], flags | 0x110, zone, 0x400);
                if (vars->range > 0) {
                    vars->timer = (s32)((vars->min + rand_below(vars->range - vars->min)) * 60.0f);
                }
            }
        }
        return;
    }
    point = vu0_add_xyz(vu0_turn(local, zone->matrix), zone->position);
    range = def;
    distance = length_of(vu0_sub_xyz(camera_position_l00_menu[0], point));
    ratio = 1.0f;
    if (range->outer < distance) {
        sound_stop(zone, &vars->near);
        vars->near = -1;
        sound_stop(zone, &vars->far);
        vars->far = -1;
    } else {
        ratio = distance * (ratio / (range->outer - range->inner));
    }
    if (ratio < 0.2f) {
        f32 t = (0.2f - ratio) * 5.0f;
        f32 u = 1.0f - t;
        f32 k = (f32)def->volume / sqrt_asm(t * t + u * u);

        mix = (s32)(t * k);
        volume = (s32)(u * k);
        if (vars->far == -1 || !sound_alive(zone, vars->far)) {
            vars->far = sound_def_play_level(vars->ids[vars->which], flags | 0x110, zone, 0x400);
        }
        sound_set_volume(vars->far, mix);
    } else {
        if (vars->far != -1) {
            if (sound_alive(zone, vars->far)) {
                sound_stop_handle(vars->far);
                vars->far = -1;
            }
        }
        volume = (s32)((f32)def->volume * (1.0f - ratio));
    }
    if (vars->near == -1 || !sound_alive(zone, vars->near)) {
        if (volume > 0) {
            vars->near = sound_def_play_level(vars->ids[vars->which], flags | 0x10, zone, 0x400);
        }
    }
    if (sound_from_handle(vars->near) != 0) {
        sound_place(vars->near, &point);
    }
    sound_set_volume(vars->near, volume);
}
