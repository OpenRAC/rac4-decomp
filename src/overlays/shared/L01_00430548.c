/* cflags: @divpad -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;
struct Moby {
    u8 pad0[0xC];
    f32 fC;
    vu0_q f10;
    u8 pad20[0xB8 - 0x20];
    Moby *fB8;
};

/* A place with a radius in w. The two ends of bone n are balls n * 2 and n * 2 + 1. */
typedef union {
    vu0_q q;
    f32 f[4];
} Ball;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    s32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    s32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    s32 f30;
    u8 pad34[4];
    Moby *f38[2];
    u8 pad40[0x10];
    s32 f50[2];
    f32 f58[2];
    f32 f60[2];
    f32 f68[2];
    Ball f70[12];
    struct { f32 length; s32 pad[3]; } f130[1];
} Hit;

extern s32 func_0046C590(Moby *, void *);
extern f32 func_004725D8(f32, f32);
extern void func_00472798(vu0_q *, f32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);
extern s32 func_L01_00430348(vu0_q, vu0_q, s32, s32, f32);

/* A product of its own, not folded with the next one. */
static __inline__ f32 times(f32 a, f32 b) {
    return a * b;
}

/* The square of the length of the x and y parts of a vector. */
static __inline__ f32 flat_square(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(saved[0]);
}

/* Stores a place as seen from a middle. */
static __inline__ void seen_from(vu0_q *out, const vu0_q *middle, vu0_q place) {
    *out = vu0_sub_xyz(place, *middle);
}

/* Gives a ball its radius. */
static __inline__ void set_size(Ball *ball, f32 size) {
    ball->q = vu0_set_w(ball->q, vu0_w_float(size));
}

/* Runs the empty constructor of n vectors. */
static __inline__ void construct(s32 n) {
    s32 left;

    for (left = n - 1; left != -1; left--) {
    }
}

/* The reach (squared, over the ground) and the rise that a ball needs around a middle. at is the middle again: here it is a
 * copy that stays in a register. */
static __inline__ void measure_copy(f32 *reach, f32 *rise, const Ball *ball, f32 size, vu0_q middle, const vu0_q *at) {
    *reach = flat_square(vu0_sub_xyz(ball->q, middle)) + size * size;
    *rise = fabs_asm(vu0_lane_z(ball->q) - vec_z(*at)) + size;
}

/* The same with at in memory. */
static __inline__ void measure_from(f32 *reach, f32 *rise, const Ball *ball, f32 size, vu0_q middle, vu0_q at) {
    *reach = flat_square(vu0_sub_xyz(ball->q, middle)) + size * size;
    *rise = fabs_asm(vu0_lane_z(ball->q) - vu0_lane_z(at)) + size;
}

/* The same for one middle. */
static __inline__ void measure(f32 *reach, f32 *rise, const Ball *ball, f32 size, vu0_q middle) {
    measure_copy(reach, rise, ball, size, middle, &middle);
}

/* The greater of two numbers. */
static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Throws pieces from random places along the bones of an object, count pairs of them, and keeps half of the places for the next
 * time; measures the reach and height of the object on the way. Later calls throw the places that were kept. */
void func_L01_00430548(Moby *moby, Hit *hit, vu0_q *velocity, s32 count, s32 glow, s32 colour) {
    Ball points[24];
    vu0_q center = moby->fB8->f10;
    s32 i;
    f32 size;
    f32 step, at, pos, base, radius, height, reach, rise;
    Ball *balls = (Ball *)0x70000000;
    s32 section, bone, index, n;
    s32 loaded, bones, start;

    if (hit->f30) {
        s32 i;

        size = times(moby->fC, 0.0009765625f);
        size = times(size, 0.3f);
        for (i = 0; i < hit->f30; i++) {
            if ((func_L01_00430348(vu0_add_xyz(hit->f70[i].q, center), *velocity, glow, colour, size) ^ 1) & 0xFF) {
                hit->f30 = 0;
                return;
            }
        }
        hit->f30 = 0;
        return;
    }
    count *= 2;
    construct(24);
    step = hit->f14 / count;
    pos = 0.0f;
    base = pos;
    bone = 0;
    start = 0;
    section = -1;
    loaded = 0;
    for (i = 0; i < count && bone < hit->f10 && section < hit->fC; i++) {
        at = i * step + func_004725D8(0.0f, step);
        for (; bone < hit->f10; bone++) {
            f32 end;

            if (section < 0) {
                end = base + hit->f24;
                if (end < at) {
                    pos = end;
                    base = pos;
                    bone = start + hit->f20;
                    section++;
                    loaded = 0;
                    start = bone;
                    continue;
                }
            } else {
                end = base + hit->f58[section];
                if (end < at) {
                    pos = end;
                    base = pos;
                    bone = start + hit->f50[section];
                    section++;
                    loaded = 0;
                    start = bone;
                    continue;
                }
                if (hit->f38[section] == 0) {
                    pos = end;
                    base = pos;
                    bone = start + hit->f50[section];
                    section++;
                    loaded = 0;
                    start = bone;
                    i -= bone < hit->f10;
                    break;
                }
            }
            if (!loaded) {
                if (section < 0) {
                    bones = func_0046C590(moby->fB8, (Ball *)0x70000000);
                } else {
                    bones = func_0046C590(hit->f38[section], (Ball *)0x70000000);
                }
                height = 0.0f;
                loaded = 1;
                radius = height;
            }
            for (index = bone - start; index < bones; index++) {
                end = pos + hit->f130[bone].length;
                if (end < at) {
                    pos = end;
                    bone++;
                } else {
                    Ball *tip = &balls[index * 2 + 1];
                    f32 b = vu0_lane_w(tip->q);
                    f32 a = vu0_lane_w(tip[-1].q);
                    f32 t = 1.0f;
                    Ball *ball = &balls[index * 2];

                    if (b == 0.0f) {
                        size = a;
                        func_00472798(&points[i].q, 0.0f, size);
                        points[i].q = vu0_add_xyz(points[i].q, tip[-1].q);
                        measure_from(&reach, &rise, &tip[-1], size, center, center);
                        radius = larger(radius, reach);
                        height = larger(height, rise);
                    } else {
                        vu0_q place;
                        vu0_q middle = center;

                        t = func_004725D8(0.0f, t);
                        place = func_004756E0(ball->q, tip->q, t);
                        size = func_004756D0(a, b, t);
                        func_00472798(&points[i].q, 0.0f, size);
                        points[i].q = vu0_add_xyz(points[i].q, place);
                        measure_copy(&reach, &rise, ball, a, center, &middle);
                        radius = larger(radius, reach);
                        height = larger(height, rise);
                        measure_from(&reach, &rise, tip, b, middle, center);
                        radius = larger(radius, reach);
                        height = larger(height, rise);
                    }
                    set_size(&points[i], size);
                    break;
                }
            }
            for (; index < bones; index++) {
                Ball *tip = &balls[index * 2 + 1];
                vu0_q place = tip[-1].q;
                f32 b = tip->f[3];
                f32 a = vec_w(place);

                if (b == 0.0f) {
                    measure(&reach, &rise, &tip[-1], a, center);
                    radius = larger(radius, reach);
                    height = larger(height, rise);
                } else {
                    measure(&reach, &rise, &tip[-1], a, center);
                    radius = larger(radius, reach);
                    height = larger(height, rise);
                    measure(&reach, &rise, tip, b, center);
                    radius = larger(radius, reach);
                    height = larger(height, rise);
                }
            }
            if (section < 0) {
                hit->f28 = radius;
                hit->f2C = height;
            } else {
                hit->f60[section] = radius;
                hit->f68[section] = height;
            }
            break;
        }
        if (bone == hit->f10) {
            break;
        }
    }
    count = i;
    hit->f18 = hit->f28;
    hit->f1C = hit->f2C;
    for (n = 0; n < hit->fC; n++) {
        hit->f18 = hit->f18 < hit->f60[n] ? hit->f60[n] : hit->f18;
        hit->f1C = hit->f1C < hit->f68[n] ? hit->f68[n] : hit->f1C;
    }
    hit->f30 = 0;
    for (i = 0; i < count; i += 2) {
        vu0_q middle = center;

        seen_from(&hit->f70[hit->f30].q, &middle, points[i].q);
        hit->f30++;
    }
    size = times(moby->fC, 0.0009765625f);
    size = times(size, 0.3f);
    for (i = 1; i < count; i += 2) {
        if ((func_L01_00430348(points[i].q, *velocity, glow, colour, size) ^ 1) & 0xFF) {
            return;
        }
    }
}
