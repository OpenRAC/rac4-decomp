/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
/* PAL near miss. BYTES 1068/1984 (335 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_004312F8 nonmatching/pal/shared/func_L01_004312F8.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;
struct Moby {
    u8 pad00[0xC];
    f32 scale;
    vu0_q position;
    u8 pad20[0x98];
    Moby *parent;
};

typedef struct {
    u8 pad00[0xC];
    s32 parts;
    s32 total;
    f32 length;
    f32 reach;
    f32 height;
    s32 firstCount;
    f32 firstLength;
    f32 firstReach;
    f32 firstHeight;
    s32 made;
    s32 f34;
    Moby *moby[6];
    s32 count[2];
    f32 partLength[2];
    f32 partReach[2];
    f32 partHeight[2];
    vu0_q points[12];
    struct {
        f32 length;
        f32 f04[3];
    } segment[1];
} Trail;

typedef union {
    vu0_q v;
    struct {
        f32 x, y, z, w;
    } f;
} Point;

extern s32 func_L01_004310C8(vu0_q, vu0_q, f32, s32, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_0046CE70(Moby *, s32);
extern void func_00473078(vu0_q *, f32, f32);
extern vu0_q func_00475FC0(vu0_q, vu0_q, f32);
extern f32 func_00475FB0(f32, f32, f32);

static __inline__ f32 reach_xy(vu0_q at, vu0_q origin, vu0_q *saved) {
    vu0_q sum = vu0_sum_xy(vu0_square(vu0_sub_xyz(at, origin)));

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 to_metres(f32 size) {
    return size * (1.0f / 1024.0f);
}

/* Whether the last glow could not be made. */
static __inline__ s32 fails(s32 made) {
    return (u8)(made ^ 1);
}

/* The bones of an object: two ends each, the radius in w. */

/* Spreads points at random over the bones of an object and of what hangs on it, and lets each of them glow. */
void func_L01_004312F8(Moby *moby, Trail *trail, vu0_q *velocity, s32 count, s32 arg4, s32 arg5) {
    vu0_q points[24];
    vu0_q saved[1];
    vu0_q origin;
    vu0_q center;
    Point *ends;
    f32 size;
    f32 step;
    f32 target;
    f32 at;
    f32 done;
    f32 reach;
    f32 height;
    s32 loaded;
    s32 bones;
    s32 base;
    s32 part;
    s32 i, j, k, n;

    origin = moby->parent->position;
    if (trail->made != 0) {
        size = to_metres(moby->scale) * 0.3f;
        for (n = 0; n < trail->made; n++) {
            if (fails(func_L01_004310C8(vu0_add_xyz(trail->points[n], origin), *velocity, size, arg4, arg5))) {
                goto made;
            }
        }
    made:
        trail->made = 0;
        return;
    }
    count *= 2;
    {
        s32 c;

        for (c = 23; c != -1; c--) {
        }
    }
    step = trail->length / (f32)count;
    at = 0.0f;
    done = at;
    base = 0;
    j = 0;
    part = -1;
    loaded = 0;
    for (i = 0; i < count && j < trail->total && part < trail->parts; i++) {
        target = (f32)i * step + func_00472EB8(0.0f, step);
        for (; j < trail->total; j++) {
            f32 next;

            if (part < 0) {
                next = done + trail->firstLength;
                if (next < target) {
                    at = next;
                    done = at;
                    part++;
                    loaded = 0;
                    j = base + trail->firstCount;
                    base = j;
                    continue;
                }
            } else {
                next = done + trail->partLength[part];
                if (next < target) {
                    at = next;
                    done = at;
                    j = base + trail->count[part++];
                    loaded = 0;
                    base = j;
                    continue;
                }
                if (trail->moby[part] == 0) {
                    at = next;
                    done = at;
                    j = base + trail->count[part++];
                    loaded = 0;
                    base = j;
                    if (j < trail->total) {
                        i--;
                    }
                    break;
                }
            }
            if (!loaded) {
                bones = func_0046CE70(part < 0 ? moby->parent : trail->moby[part], 0x70000000);
                loaded = 1;
                height = 0.0f;
                reach = height;
            }
            ends = (Point *)0x70000000;
            center = origin;
            for (k = j - base; k < bones; k++) {
                next = at + trail->segment[j].length;
                if (next < target) {
                    at = next;
                    j++;
                } else {
                    Point *from = &ends[k * 2];
                    f32 first = ends[k * 2].f.w;
                    f32 last = ends[k * 2 + 1].f.w;
                    f32 radius = 1.0f;
                    f32 d, z, r, h;

                    if (last == 0.0f) {
                        radius = first;
                        func_00473078(&points[i], 0.0f, radius);
                        points[i] = vu0_add_xyz(points[i], ends[k * 2].v);
                        d = reach_xy(ends[k * 2].v, origin, saved);
                        z = __builtin_fabsf(ends[k * 2].f.z - vu0_lane_z(origin));
                        r = d + radius * radius;
                        h = z + radius;
                    } else {
                        vu0_q middle;

                        radius = func_00472EB8(0.0f, radius);
                        middle = func_00475FC0(from->v, ends[k * 2 + 1].v, radius);
                        radius = func_00475FB0(first, last, radius);
                        func_00473078(&points[i], 0.0f, radius);
                        points[i] = vu0_add_xyz(points[i], middle);
                        d = reach_xy(from->v, origin, saved);
                        z = __builtin_fabsf(from->f.z - vec_z(center));
                        r = d + first * first;
                        h = z + first;
                        reach = r > reach ? r : reach;
                        height = h > height ? h : height;
                        d = reach_xy(ends[k * 2 + 1].v, center, saved);
                        z = __builtin_fabsf(ends[k * 2 + 1].f.z - vu0_lane_z(origin));
                        r = d + last * last;
                        h = z + last;
                    }
                    reach = r > reach ? r : reach;
                    height = h > height ? h : height;
                    points[i] = vu0_set_w(points[i], vu0_w_float(radius));
                    break;
                }
            }
            for (; k < bones; k++) {
                vu0_q from = ends[k * 2].v;
                f32 first = vec_w(from);
                f32 last = ends[k * 2 + 1].f.w;
                f32 d, z, r, h;

                if (last == 0.0f) {
                    d = reach_xy(from, origin, saved);
                    z = __builtin_fabsf(ends[k * 2].f.z - vec_z(origin));
                    r = d + first * first;
                    h = z + first;
                } else {
                    d = reach_xy(from, origin, saved);
                    z = __builtin_fabsf(ends[k * 2].f.z - vec_z(origin));
                    r = d + first * first;
                    h = z + first;
                    reach = r > reach ? r : reach;
                    height = h > height ? h : height;
                    d = reach_xy(ends[k * 2 + 1].v, origin, saved);
                    z = __builtin_fabsf(ends[k * 2 + 1].f.z - vec_z(origin));
                    r = d + last * last;
                    h = z + last;
                }
                reach = r > reach ? r : reach;
                height = h > height ? h : height;
            }
            if (part < 0) {
                trail->firstReach = reach;
                trail->firstHeight = height;
            } else {
                trail->partReach[part] = reach;
                trail->partHeight[part] = height;
            }
            break;
        }
        if (j == trail->total) {
            break;
        }
    }
    count = i;
    trail->reach = trail->firstReach;
    trail->height = trail->firstHeight;
    for (n = 0; n < trail->parts; n++) {
        trail->reach = trail->reach > trail->partReach[n] ? trail->reach : trail->partReach[n];
        trail->height = trail->height > trail->partHeight[n] ? trail->height : trail->partHeight[n];
    }
    trail->made = 0;
    for (i = 0; i < count; i += 2) {
        trail->points[trail->made] = vu0_sub_xyz(points[i], origin);
        trail->made++;
    }
    size = to_metres(moby->scale) * 0.3f;
    for (i = 1; i < count; i += 2) {
        if (fails(func_L01_004310C8(points[i], *velocity, size, arg4, arg5))) {
            break;
        }
    }
}
