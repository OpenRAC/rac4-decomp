/* cflags: @divpad -mvu0-use-vf0-vf4 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"

/* A volume that a sound comes through; kind 1 keeps it in. */
typedef struct {
    u32 kind : 8;
    u32 index : 24;
} Entry;

typedef struct {
    vu0_q size[3];
    vu0_q center;
    vu0_q inverse[4];
} Shape;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 pad18[8];
    s32 f20[16];
    s32 f60[16];
    Entry fA0[32];
} Vars;

typedef struct {
    u8 pad0[8];
    Vars *f8;
    u8 padC[0x40 - 0xC];
    vu0_q f40;
} Emitter;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x20 - 0x11];
    vu0_q f20;
    u8 pad30[0x40 - 0x30];
    Emitter *f40;
} Sound;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[8];
    u8 f18;
    u8 pad19[7];
} Def;

typedef struct {
    s32 f0[2];
} Sides;

typedef struct {
    vu0_q q;
} Vector;

extern vu0_q D_L00_004AB7B0[];
vu0_q *D_00222010 = D_L00_004AB7B0;
extern Sides D_00222018[];
extern Def *sound_defs;
extern Shape *sound_occluder_shapes;
extern vu0_q camera_position[];
extern f32 D_70000400;
extern Entry D_70000404;
extern Sound *sound_from_handle(s16);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 func_L00_00592900(const vu0_q *, const vu0_q *, const vu0_q *);
extern f32 func_L00_005929A8(vu0_q *, vu0_q *, vu0_q *, s32, s32);
extern f32 func_L00_00600E90(const vu0_q *, const vu0_q *);
extern s32 func_L00_0066D510(s32, s32, Emitter *, s32);
extern void func_L00_0066D6B0(s16, s32);

/* Turns a point into the space of a shape. */
static __inline__ void to_shape(vu0_q *out, vu0_q v, const Shape *shape) {
    *out = vu0_sub_xyz(v, shape->center);
    *out = vu0_turn(*out, shape->inverse);
}

/* The dot product of two vectors, in the x lane. */
static __inline__ vu0_q dot_q(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_by(vu0_mul(a, b), vu0_ones(), &acc);
    return saved[0];
}

/* The dot product as a float. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    return vu0_read_x(dot_q(a, b));
}

static __inline__ void set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

static __inline__ vu0_q corner_of(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The unit vector of v; a zero vector stays zero. */
static __inline__ vu0_q direction(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* The squared distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q way = vu0_sub_xyz(a, b);

    return dot(way, way);
}

static __inline__ s32 is_playing(Emitter *self, s16 handle) {
    s32 playing = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != 0 && self == sound->f40) {
        playing = sound->f10 != 0;
    }
    return playing;
}

/* Starts a sound of an emitter. */
static __inline__ s32 begin(Emitter *self, s32 index) {
    return func_L00_0066D510(index, sound_defs[index].f18 ? 0x34 : 0x30, self, 0x400);
}

/* Sets the volume and the place of a sound. */
static __inline__ void update(const s32 *index, f32 gain, vu0_q place) {
    s32 volume = sound_defs[*index].fC;
    Sound *sound;

    if (volume > 0x400) {
        volume = 0x400;
    }
    func_L00_0066D6B0(*index, (s32)(volume * gain));
    sound = sound_from_handle(*index);
    if (sound != 0) {
        sound->f20 = place;
    }
}

/* Plays the two sounds of an emitter that stands behind walls: the first time it packs its list of volumes, afterwards it
 * sorts the ones between it and the listener by distance in the scratchpad, cuts the line to the listener by the six sides
 * of each and takes from the gain what the nearest one swallows. */
void func_L00_00592E60(Emitter *self) {
    Vars *pvars = self->f8;

    switch (pvars->fC) {
    case 0: {
        Entry *entry;
        s32 i;

        pvars->f8 = 0;
        entry = pvars->fA0;
        for (i = 0; i < 16; i++) {
            if (pvars->f60[i] != -1) {
                entry->index = pvars->f60[i];
                entry->kind = 0;
                entry++;
            }
            if (pvars->f20[i] != -1) {
                entry->index = pvars->f20[i];
                entry->kind = 1;
                entry++;
            }
        }
        pvars->fC = 1;
        pvars->f8 = ((u32)entry - (u32)pvars->fA0) / 4;
        break;
    }
    case 1: {
        vu0_q here;
        vu0_q listener;
        Entry *list = (Entry *)0x70000000;
        f32 *distances = (f32 *)0x70000080;
        f32 gain = 1.0f;
        s32 count = 0;
        s32 i;

        listener = camera_position[0];
        here = self->f40;
        for (i = 0; i < pvars->f8; i++) {
            Entry *entry = &pvars->fA0[i];
            Shape *shape = &sound_occluder_shapes[entry->index];
            vu0_q from;
            vu0_q to;

            to_shape(&from, here, shape);
            to_shape(&to, listener, shape);
            if (func_L00_00600E90(&from, &to) >= 0.0f) {
                s32 j;

                distances[count] = distance2(self->f40, shape->center);
                list[count] = *entry;
                for (j = count; j > 0; j--) {
                    if (distances[j] < distances[j - 1]) {
                        D_70000400 = distances[j - 1];
                        distances[j - 1] = distances[j];
                        distances[j] = D_70000400;
                        D_70000404 = list[j - 1];
                        list[j - 1] = list[j];
                        list[j] = D_70000404;
                    }
                }
                count++;
            }
        }
        for (i = 0; i < count; i++) {
            Entry *e;
            Shape *shape;
            Vector from;
            Vector to;
            vu0_q start;
            vu0_q end;
            f32 depth[2];
            vu0_q corners[2];
            vu0_q xy;
            vu0_q zw;
            Sides sides;
            s32 side;

            e = list;
            e += i;
            shape = &sound_occluder_shapes[e->index];
            to_shape(&from.q, here, shape);
            to_shape(&to.q, listener, shape);
            xy = vu0_pair_const_q(0x3F800000, 0x3F800000);
            zw = vu0_pair_const_q(0x3F800000, 0);
            corners[0] = pcpyld_asm(zw, xy);
            corners[1] = corner_of(vu0_pair_const_q(0xBF800000, 0xBF800000), vu0_pair_const_q(0xBF800000, 0));
            sides = D_00222018[0];
            start = from.q;
            end = to.q;
            for (side = 0; side < 6; side++) {
                vu0_q v;
                vu0_q plane;

                v = vu0_sub_xyz(start, *(corners + (side & 1)));
                v = direction(v);
                vu0_store_x(&depth[0], dot_q(v, D_00222010[side]));
                v = vu0_sub_xyz(end, *(corners + (side & 1)));
                v = direction(v);
                depth[1] = vu0_read_x(dot_q(v, D_00222010[side]));
                plane = D_00222010[side];
                set_w(&plane, -dot(*(corners + (side & 1)), D_00222010[side]));
                if (depth[0] < 0.0f) {
                    if (depth[1] > 0.0f) {
                        f32 part = func_L00_00592900(&start, &end, &plane);

                        end = vector_lerp(start, end, part);
                        sides.f0[1] = side;
                    }
                } else if (depth[1] < 0.0f) {
                    f32 part = func_L00_00592900(&start, &end, &plane);

                    start = vector_lerp(start, end, part);
                    sides.f0[0] = side;
                }
            }
            if (sides.f0[0] != -1 && sides.f0[1] != -1 && i == 0) {
                gain -= func_L00_005929A8(&from.q, &to.q, &start, sides.f0[0], sides.f0[1]);
            }
        }
        gain = gain < 0.0f ? 0.0f : gain;
        if (pvars->f10 == -1 || !is_playing(self, pvars->f10)) {
            pvars->f10 = begin(self, pvars->f0);
        }
        if (pvars->f14 == -1 || !is_playing(self, pvars->f14)) {
            pvars->f14 = begin(self, pvars->f4);
        }
        if (pvars->f14 != -1 && is_playing(self, pvars->f14)) {
            update(&pvars->f4, gain, here);
        }
        if (pvars->f10 != -1 && is_playing(self, pvars->f10)) {
            update(&pvars->f0, 1.0f, here);
        }
        break;
    }
    }
}
