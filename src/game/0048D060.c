/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u16 f0;
    u8 f2;
    u8 pad3[0xD];
    vu0_q f10;
} Area;

typedef struct {
    u8 pad0[0x3014];
    s32 f3014;
    Area *f3018;
} World;

extern World *D_002214D8;
extern s32 func_0048B688(Area *, const vu0_q *, vu0_q *);
extern f32 func_0048B580(Area *, const vu0_q *, vu0_q *);

/* The squared length of a vector, in x. */
static __inline__ vu0_q length_squared(vu0_q v, vu0_q ones) {
    vu0_q sum, product;

    __asm__("vmul.xyzw %1, %2, %2\n\tvadday.x ACC, %1, %1y\n\tvmaddz.x %0, %3, %1z"
            : "=j"(sum), "=&j"(product) : "j"(v), "j"(ones));
    return sum;
}

/* The area that holds the point, or else the closest one, and its distance; 0xFFFF for none. */
u16 func_0048D060(const vu0_q *point, f32 *distance) {
    World *world = D_002214D8;
    s32 best;
    Area *area, *end;
    f32 inside, outside;
    s32 i;

    if (world == 0) {
        return 0xFFFF;
    }
    best = 0xFFFF;
    inside = outside = 1000000.0f;
    area = world->f3018;
    end = area + world->f3014;

    for (i = 0; area < end; area++, i++) {
        vu0_q saved[1], where;
        if ((area->f2 ^ 1) & 1) {
            continue;
        }
        if (area->f0 == 5) {
            continue;
        }
        if (func_0048B688(area, point, &where)) {
            register vu0_q ones __asm__("vf3"); /* FAKEMATCH: a pin; loop.c moves the ones of any other variable out of the loop and spills them, and local-alloc gives them $vf2. */
            vu0_q d;

            __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones));
            d = length_squared(vu0_sub_xyz(*point, area->f10), ones);

            saved[0] = d;
            if (vu0_read_x(d) < inside) {
                best = i;
                outside = 0.0f;
                __asm__(""); /* FAKEMATCH: an empty barrier; without it sched1 reads d before the two constants are set. */
                inside = vec_x(d);
            }
        } else if (0.0f < outside) {
            f32 d = func_0048B580(area, point, &where);
            if (d < outside) {
                outside = d;
                best = i;
            }
        }
    }
    if (distance != 0) {
        *distance = 0.0f < outside ? sqrt_asm(outside) : 0.0f;
    }
    return best;
}
