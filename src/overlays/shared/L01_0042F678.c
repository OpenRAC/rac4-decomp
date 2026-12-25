/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf14 */
#include "common.h"
#include "vu0.h"

typedef struct Vars {
    s32 f0;
    s32 f4;
    s32 f8;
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
    u8 f34;
    u8 p35[3];
    struct Moby *f38[2];
    s32 f40[2];
    s32 f48[2];
    s32 f50[2];
    f32 f58[2];
    f32 f60[2];
    f32 f68[2];
    u8 p70[0x130 - 0x70];
    vu0_q f130[1];
} Vars;

typedef struct Moby {
    u8 p0[0x10];
    vu0_q f10;
    u8 p20[3];
    u8 f23;
    u8 p24[0x30 - 0x24];
    u8 f30;
    u8 f31;
    u8 p32[2];
    u16 f34;
    u8 p36[0xAC - 0x36];
    Vars *fAC;
    u8 pB0[8];
    struct Moby *fB8;
    s16 fBC;
    u8 pBE[2];
    vu0_q fC0[3];
    vu0_q fF0;
} Moby;

typedef struct Health { u8 p0[0x14]; f32 f14; } Health;
typedef union Point { vu0_q q; struct { f32 x, y, z, w; } f; } Point;
typedef struct Shape { Point a; Point b; } Shape;
typedef struct Part { f32 total; f32 first; f32 second; f32 middle; } Part;
typedef struct Group { Moby *f0[4]; } Group;

extern Group *func_004765B0(Moby *);
extern s32 func_0046C590(void *, s32);
extern Moby *func_0046B930(s32, s32);
extern void func_00453608(void *, s32, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_00473A88(Moby *, s32, s32);
extern s32 func_L00_005EE760(s32);
extern Health *func_00476690(Moby *);
extern s32 func_004E1F90(s32, s32, Moby *);
extern s32 func_004E2038(s32, s32, Moby *, s32);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Sets the axes of a moby from its three angles. */
static __inline__ void set_rows(Moby *moby, const f32 *angle) {
    f32 sc[2];
    vu0_q lanes;
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->fC0[0] = make_row(cy * cz, cy * sz, -sy);
    moby->fC0[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    moby->fC0[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ f32 distance(vu0_q b, vu0_q a) {
    return length_xyz(vu0_sub_xyz(a, b));
}

/* The volume of a round body: its height (scaled by the caller) times the square of its radius. */
static __inline__ f32 volume_of(f32 height, f32 r) {
    return height * r * r;
}

static __inline__ f32 square_xy(vu0_q v) {
    vu0_q sum[1];
    sum[0] = vu0_sum_xy(vu0_mul(v, v));
    return vu0_read_x(sum[0]);
}

static __inline__ void sub_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* How far the sphere at p reaches from the centre: sideways (squared) and upwards. */
static __inline__ void extent(f32 *far, f32 *up, const vu0_q *p, const vu0_q *center, f32 r) {
    vu0_q away;

    sub_to(&away, p, center);
    *far = square_xy(away) + r * r;
    *up = fabs_asm(vu0_load_f((const f32 *)p + 2) - vec_z(*center)) + r;
}

static __inline__ void raise(f32 *p, f32 value) {
    *p = *p < value ? value : *p;
}

static __inline__ void place(Moby *moby, const vu0_q *position, const vu0_q *angle) {
    moby->f10 = *position;
    moby->fF0 = *angle;
    set_rows(moby, (f32 *)&moby->fF0);
}

/* Makes the effect moby 0x1E29 for a moby and up to two more: gathers their collision spheres and capsules with
 * volumes, radius and height, and hides or moves the moby; returns 1 when the effect was made. The radius and height of
 * either extra moby go to the second place of their tables (slot stays 1), as on the disc. */
s32 func_L01_0042F678(Moby *moby, const vu0_q *position, const vu0_q *angle, Moby **targets, s32 count, s32 hidden) {
    s32 numbers[2];
    f32 volumes[2];
    Part parts[64];
    f32 widths[2];
    f32 heights[2];
    Moby *list[2];
    s32 i;
    s32 number;
    s32 slot;
    s32 turn;
    s32 start;
    s32 n;
    Shape *shape;
    f32 total;
    f32 width;
    f32 height;
    f32 volume;

    for (i = 0; i < count; i++) {
        if (targets[i] != 0) {
            list[i] = targets[i];
        } else {
            count = i;
            break;
        }
    }
    if (count < 2) {
        Group *more = func_004765B0(moby);

        if (more != 0) {
            s32 j;

            for (j = 0; j < 4; j++) {
                if (more->f0[j] != 0) {
                    list[count++] = more->f0[j];
                    if (count == 2) {
                        break;
                    }
                }
            }
        }
    }
    number = 0;
    volume = 0.0f;
    width = 0.1f;
    height = 0.1f;
    for (i = 0; i < 2; i++) {
        numbers[i] = 0;
        volumes[i] = 0.0f;
        widths[i] = 0.1f;
        heights[i] = 0.1f;
    }
    n = func_0046C590(moby, 0x70000000);
    start = 0;
    total = 0.0f;
    shape = (Shape *)0x70000000;
    slot = 1;
    if ((u32)(n - 1) < 64) {
        for (turn = 0;; turn++) {
            s32 k;
            s32 next = start + n;
            s32 again = turn < count;
            f32 sum = 0.0f;
            f32 wide = 0.1f * 0.1f;
            f32 high = 0.1f;

            for (k = 0; k < n; k++) {
                f32 r;
                f32 s;
                f32 far;
                const vu0_q *a = &shape[k].a.q;
                const vu0_q *b = &shape[k].b.q;
                f32 up;

                *(s32 *)&parts[start + k].total = 0;
                s = vu0_lane_w(*b);
                r = vu0_lane_w(*a);
                if (s == parts[start + k].total) {
                    vu0_q center = moby->f10;

                    parts[start + k].first = volume_of(r * 4.18878f, r);
                    parts[start + k].total = parts[start + k].first + parts[start + k].total;
                    extent(&far, &up, a, &center, r);
                    raise(&wide, far);
                    raise(&high, up);
                } else {
                    f32 middle = (r + s) * 0.5f;
                    vu0_q center;

                    parts[start + k].first = volume_of(r * 2.0944057f, r);
                    parts[start + k].total = parts[start + k].first + parts[start + k].total;
                    parts[start + k].second = volume_of(s * 2.0944057f, s);
                    parts[start + k].total += parts[start + k].second;
                    parts[start + k].middle = volume_of(distance(*b, *a) * 3.1415927f, middle);
                    parts[start + k].total += parts[start + k].middle;
                    center = moby->f10;
                    extent(&far, &up, a, &center, r);
                    raise(&wide, far);
                    raise(&high, up);
                    extent(&far, &up, b, &center, s);
                    raise(&wide, far);
                    raise(&high, up);
                }
                sum += parts[start + k].total;
            }
            if (turn != 0) {
                numbers[turn - 1] = n;
                volumes[turn - 1] = sum;
                widths[slot] = sqrt_asm(wide);
                heights[slot] = high;
            } else {
                number = n;
                width = sqrt_asm(wide);
                height = high;
                volume = sum;
            }
            start = next;
            total += sum;
            if (!again) {
                break;
            }
            shape = (Shape *)0x70000000;
            n = func_0046C590(list[turn], (s32)shape);
            if ((u32)(n - 1) >= 64) {
                n = 0;
            } else if (n + start > 64) {
                n = 64 - start;
            }
            numbers[turn] = n;
        }
    }
    {
        Moby *effect = func_0046B930(0x1E29, start * sizeof(Part) + 0x130);

        if (effect != 0) {
            Vars *vars = effect->fAC;

            func_00453608(vars, 0, 0x140);
            vars->f34 = hidden;
            vars->f8 = 0;
            func_00473A88(effect, 1, -1);
            effect->f30 = 0xFF;
            effect->f31 = 0;
            effect->f34 |= 1;
            effect->fB8 = moby;
            if (vars->f34 != 0) {
                effect->f10 = moby->f10;
                moby->f23 = 0x80;
            } else {
                effect->f10 = *position;
                if (moby->fBC != 0x205C) {
                    place(moby, position, angle);
                }
                moby->f23 = 0;
            }
            vars->f0 = moby->f34;
            vars->f4 = func_L00_005EE760((s32)moby);
            count = count < 3 ? count : 2;
            if (start != 0) {
                vars->f18 = width;
                vars->f1C = height;
            } else {
                Health *health = func_00476690(moby);

                if (health != 0) {
                    vars->f18 = health->f14 * 1.25f;
                    vars->f1C = health->f14 * 1.5f;
                } else {
                    vars->f1C = vars->f18 = 0.5f;
                }
            }
            vars->f10 = start;
            vars->f14 = total;
            func_00453718(vars->f130, parts, start * sizeof(Part));
            vars->f20 = number;
            vars->f24 = volume;
            vars->f28 = width;
            vars->f2C = height;
            vars->fC = count;
            for (i = 0; i < count; i++) {
                Moby *other = list[i];

                vars->f38[i] = other;
                vars->f40[i] = other->f34;
                vars->f48[i] = func_L00_005EE760((s32)other);
                vars->f50[i] = numbers[i];
                vars->f58[i] = volumes[i];
                vars->f60[i] = widths[i];
                vars->f68[i] = heights[i];
                if (vars->f50[i] != 0) {
                    raise(&vars->f18, widths[i]);
                    raise(&vars->f1C, heights[i]);
                }
                if (vars->f34 != 0) {
                    other->f23 = 0x80;
                } else {
                    other->f23 = 0;
                }
            }
            vars->f30 = 0;
            func_004E1F90(0, 0, effect);
            return 1;
        }
    }
    if (hidden != 0) {
        moby->f23 = 0;
    } else {
        place(moby, position, angle);
        moby->f34 &= ~1;
        moby->f31 = 1;
    }
    func_004E2038(0, 0, moby, 0x1E29);
    return 0;
}
