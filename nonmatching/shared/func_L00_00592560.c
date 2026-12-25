/* Not matching yet: BYTES 124/924 (41 words differ) (tools/try_func.py func_L00_00592560 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"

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

extern vu0_q D_0022C9C0[];
extern SoundDef *D_002222EC;
extern s32 func_L00_00695380(vu0_q, f32);
extern s32 func_004E0148(const void *, s32, f32, f32, f32);
extern Sound *func_00453EB0(s16);
extern s32 func_004534D0(s32 *);
extern s32 func_L00_0066D510(s32, s32, void *, s32);
extern s32 func_L00_0066D6B0(s16, s32);
extern s32 func_00472560(s32);
extern void func_004E1AE8(s32);

static __inline__ void put(vu0_q *out, vu0_q value) {
    *out = value;
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

static __inline__ f32 length_shared(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_square(v), vu0_ones()), saved));
}

static __inline__ s32 sound_alive(Zone *zone, s16 handle) {
    s32 alive = 0;
    Sound *sound = func_00453EB0(handle);
    if (sound != 0 && zone == sound->owner) {
        alive = sound->playing != 0;
    }
    return alive;
}

/* Plays the looping sound of a box zone with a volume that falls with the camera's distance from the box,
 * placed at the nearest point of the box, and stops it once the camera is outside the box's bounding radius.
 * extent is read before it is set, as on the disc: only its w is left. */
void func_L00_00592560(Zone *zone) {
    Vars *vars = zone->vars;
    vu0_q offset = vu0_sub_xyz(D_0022C9C0[0], zone->position);
    vu0_q extent;
    vu0_q nearest;
    vu0_q local;
    f32 reach;
    f32 distance;
    s32 acc;

    offset = vu0_set_w(offset, vu0_w_bits(0));
    local = vu0_turn_acc(offset, zone->matrix, acc);
    nearest = local;
    extent = vu0_set_xyz(extent, vu0_pack(vu0_pair(zone->extent, zone->extent), vu0_pair(zone->extent, 0)));
    reach = length(vu0_turn_acc(extent, zone->matrix, acc));
    distance = length(nearest);
    if (distance < reach) {
        s32 flags = 0x10;
        s32 volume;

        if (func_L00_00695380(local, 1.00001001f)) {
            volume = D_002222EC[vars->sound].volume;
        } else {
            f32 closest;

            nearest = vu0_max_x(local, vu0_const_x(0xBF800000));
            nearest = vu0_min_x(nearest, vu0_const_x(0x3F800000));
            nearest = vu0_max_y(nearest, vu0_const_x(0xBF800000));
            nearest = vu0_min_y(nearest, vu0_const_x(0x3F800000));
            nearest = vu0_max_z(nearest, vu0_const_x(0xBF800000));
            nearest = vu0_min_z(nearest, vu0_const_x(0x3F800000));
            closest = length_shared(nearest);
            volume = func_004E0148(&D_002222EC[vars->sound], 0, distance, closest, reach);
        }
        if (D_002222EC[vars->sound].looping) {
            flags = 0x14;
        }
        if (!sound_alive(zone, vars->handle)) {
            if (func_004534D0(&vars->timer)) {
                vars->handle = func_L00_0066D510(vars->sound, flags, zone, volume);
                if (vars->range > 0) {
                    vars->timer = (s32)((vars->min + func_00472560(vars->range - vars->min)) * 60.0f);
                }
            } else {
                vars->handle = -1;
            }
        }
        if (vars->handle != -1) {
            vu0_q world;
            Sound *sound;

            func_L00_0066D6B0(vars->handle, volume);
            world = vu0_add_xyz(vu0_turn(nearest, zone->inverse), zone->position);
            sound = func_00453EB0(vars->handle);
            if (sound != 0) {
                sound->position = world;
            }
        }
    } else {
        Sound *sound = func_00453EB0(vars->handle);
        if (sound != 0 && zone == sound->owner && sound->playing) {
            func_004E1AE8(vars->handle);
            vars->handle = -1;
        }
    }
}
