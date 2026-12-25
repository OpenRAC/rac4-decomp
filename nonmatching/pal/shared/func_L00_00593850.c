/* cflags: @divpad -mvu0-use-vf0-vf4 */
/* PAL near miss. SIZE ours 2168 / disc 2144.
 * Check: python3 tools/check_func.py --version pal func_L00_00593850 nonmatching/pal/shared/func_L00_00593850.c --diff */
#include "common.h"
#include "vu0.h"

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

extern vu0_q *D_L00_00222100;
extern Sides D_L00_00222108[];
extern Def *D_L00_002223EC;
extern Shape *D_L01_00222EA0;
extern vu0_q D_L00_0022CAC0[];
extern f32 D_70000400;
extern s32 D_70000404;
extern Sound *func_004546C8(s16);
extern vu0_q func_00475FC0(vu0_q, vu0_q, f32);
extern f32 func_L00_005932F0(const vu0_q *, const vu0_q *, const vu0_q *);
extern f32 func_L00_00593398(vu0_q *, vu0_q *, vu0_q *, s32, s32);
extern f32 func_L00_00603AF0(const vu0_q *, const vu0_q *);
extern s32 func_L00_00670B18(s32, s32, Emitter *, s32);
extern void func_L00_00670CB8(s16, s32);

/* Turns a point into the space of a shape. */
static __inline__ void to_shape(vu0_q *out, vu0_q v, const Shape *shape) {
    *out = vu0_sub_xyz(v, shape->center);
    *out = vu0_turn(*out, shape->inverse);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The dot product, with the weight made first. */
static __inline__ f32 depth_of(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q weight = vu0_ones();
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(b, a), weight, acc);
    return vu0_read_x(saved[0]);
}

static __inline__ void set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

/* The plane through a point with a normal. */
static __inline__ void make_plane(vu0_q *plane, vu0_q point, const vu0_q *normal) {
    *plane = *normal;
    *plane = vu0_set_w(*plane, vu0_w_float(-dot(point, *normal)));
}

static __inline__ void make_plane2(vu0_q *plane, vu0_q point, vu0_q normal) {
    *plane = normal;
    *plane = vu0_set_w(*plane, vu0_w_float(-dot(point, normal)));
}

static __inline__ f32 dot_at(const vu0_q *a, const vu0_q *b) {
    return dot(*a, *b);
}

static __inline__ f32 dot_x(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_lane_x(saved[0]);
}

static __inline__ vu0_q corner(u64 high, u64 low) {
    return vu0_pack(low, high);
}

/* The squared distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q way = vu0_sub_xyz(a, b);

    return dot(way, way);
}

/* Whether a sound still plays for an emitter. */
static __inline__ s32 is_playing(Emitter *self, s16 handle) {
    s32 playing = 0;
    Sound *sound = func_004546C8(handle);

    if (sound != 0 && self == sound->f40) {
        playing = sound->f10 != 0;
    }
    return playing;
}

/* Starts a sound of an emitter. */
static __inline__ s32 begin(Emitter *self, s32 index) {
    return func_L00_00670B18(index, D_L00_002223EC[index].f18 ? 0x34 : 0x30, self, 0x400);
}

/* Sets the volume and the place of a sound. */
static __inline__ void update(const s32 *index, f32 gain, vu0_q place) {
    s32 volume = D_L00_002223EC[*index].fC;
    Sound *sound;

    if (volume > 0x400) {
        volume = 0x400;
    }
    func_L00_00670CB8(*index, (s32)(volume * gain));
    sound = func_004546C8(*index);
    if (sound != 0) {
        sound->f20 = place;
    }
}

/* Plays the two sounds of an emitter that stands behind walls: the first time it packs its list of volumes, afterwards it
 * sorts the ones between it and the listener by distance in the scratchpad, cuts the line to the listener by the six sides
 * of each and takes from the gain what the nearest one swallows. */
void func_L00_00593850(Emitter *self) {
    Vars *vars = self->f8;

    switch (vars->fC) {
    case 0: {
        Entry *entry;
        s32 i;

        vars->f8 = 0;
        entry = vars->fA0;
        for (i = 0; i < 16; i++) {
            if (vars->f60[i] != -1) {
                entry->index = vars->f60[i];
                entry->kind = 0;
                entry++;
            }
            if (vars->f20[i] != -1) {
                entry->index = vars->f20[i];
                entry->kind = 1;
                entry++;
            }
        }
        vars->fC = 1;
        vars->f8 = ((u32)entry - (u32)vars->fA0) / 4;
        break;
    }
    case 1: {
        vu0_q here;
        vu0_q listener;
        f32 *distances = (f32 *)0x70000080;
        f32 gain = 1.0f;
        s32 count = 0;
        s32 i;

        listener = D_L00_0022CAC0[0];
        here = self->f40;
        for (i = 0; i < vars->f8; i++) {
            Entry *entry = &vars->fA0[i];
            Shape *shape = &D_L01_00222EA0[entry->index];
            vu0_q from;
            vu0_q to;

            to_shape(&from, here, shape);
            to_shape(&to, listener, shape);
            if (func_L00_00603AF0(&from, &to) >= 0.0f) {
                s32 j;

                distances[count] = distance2(self->f40, shape->center);
                ((s32 *)0x70000000)[count] = *(s32 *)entry;
                for (j = count; j > 0; j--) {
                    if (distances[j] < distances[j - 1]) {
                        D_70000400 = distances[j - 1];
                        distances[j - 1] = distances[j];
                        distances[j] = D_70000400;
                        D_70000404 = ((s32 *)0x70000000)[j - 1];
                        ((s32 *)0x70000000)[j - 1] = ((s32 *)0x70000000)[j];
                        ((s32 *)0x70000000)[j] = D_70000404;
                    }
                }
                count++;
            }
        }
        for (i = 0; i < count; i++) {
            Shape *shape = &D_L01_00222EA0[((Entry *)0x70000000)[i].index];
            vu0_q from;
            vu0_q to;
            vu0_q start;
            vu0_q end;
            f32 depth[2];
            vu0_q corners[2];
            Sides sides;
            u64 high;
            s32 side;

            to_shape(&from, here, shape);
            to_shape(&to, listener, shape);
            corners[0] = vu0_pack(vu0_pair_const(0x3F800000, 0x3F800000), vu0_pair_const(0x3F800000, 0));
            corners[1] = vu0_pack(vu0_pair_const(0xBF800000, 0xBF800000), vu0_pair_const(0xBF800000, 0));
            sides = D_L00_00222108[0];
            start = from;
            end = to;
            for (side = 0; side < 6; side++) {
                vu0_q way;
                vu0_q back;
                s32 odd = side & 1;
                vu0_q plane;

                way = vu0_sub_xyz(start, *(corners + (side & 1)));
                vu0_normalize(&way);
                depth[0] = depth_of(way, D_L00_00222100[side]);
                back = vu0_sub_xyz(end, *(corners + (side & 1)));
                vu0_normalize(&back);
                depth[1] = depth_of(back, D_L00_00222100[side]);
                plane = D_L00_00222100[side];
                set_w(&plane, -dot(*(corners + (side & 1)), D_L00_00222100[side]));
                if (depth[0] < 0.0f) {
                    if (depth[1] > 0.0f) {
                        f32 part = func_L00_005932F0(&start, &end, &plane);

                        end = func_00475FC0(start, end, part);
                        sides.f0[1] = side;
                    }
                } else if (depth[1] < 0.0f) {
                    f32 part = func_L00_005932F0(&start, &end, &plane);

                    start = func_00475FC0(start, end, part);
                    sides.f0[0] = side;
                }
            }
            if (sides.f0[0] != -1 && sides.f0[1] != -1 && i == 0) {
                gain -= func_L00_00593398(&from, &to, &start, sides.f0[0], sides.f0[1]);
            }
        }
        gain = fmax_asm(gain, 0.0f);
        if (vars->f10 == -1 || !is_playing(self, vars->f10)) {
            vars->f10 = begin(self, vars->f0);
        }
        if (vars->f14 == -1 || !is_playing(self, vars->f14)) {
            vars->f14 = begin(self, vars->f4);
        }
        if (vars->f14 != -1 && is_playing(self, vars->f14)) {
            update(&vars->f4, gain, here);
        }
        if (vars->f10 != -1 && is_playing(self, vars->f10)) {
            update(&vars->f0, 1.0f, here);
        }
        break;
    }
    }
}
