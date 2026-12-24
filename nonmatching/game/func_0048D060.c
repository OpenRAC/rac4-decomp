/* Not matching yet: BYTES 19/448 (tools/try_func.py func_0048D060 --diff). Not part of the build. */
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

static __inline__ vu0_q fresh_ones(void) {
    vu0_q ones; s32 a;
    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones), "=l"(a));
    return ones;
}

static __inline__ f32 read2(vu0_q v) {
    f32 x;
    vu0_q bits = v;
    __asm__("mtc1 %1, %0" : "=f"(x) : "r"(bits));
    return x;
}

static __inline__ vu0_q sum3(vu0_q v, vu0_q weight) {
    s32 acc;
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
    __asm__("vmaddz.x %0, %0, %1z" : "+j"(weight) : "j"(v), "l"(acc));
    return weight;
}

static __inline__ vu0_q sum4(vu0_q v, vu0_q weight) {
    vu0_q sum;
    s32 acc;
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
    __asm__("vmaddz.x %0, %1, %2z" : "=&j"(sum) : "j"(weight), "j"(v), "l"(acc));
    return sum;
}

static __inline__ f32 read3(vu0_q v) {
    f32 x;
    __asm__("qmfc2.ni $2, %1\n\tmtc1 $2, %0" : "=f"(x) : "j"(v) : "$2");
    return x;
}

/* The area that holds the point, or else the closest one, and its distance; 0xFFFF for none. */
u16 func_0048D060(const vu0_q *point, f32 *distance) {
    World *world = D_002214D8;
    s32 best;
    Area *area, *end;
    vu0_q closest;
    f32 inside, outside;
    s32 i;

    if (world == 0) return 0xFFFF;
        best = 0xFFFF;
        inside = outside = 1000000.0f;
        area = world->f3018;
        end = area + world->f3014;

        for (i = 0; area < end; area++, i++) {
            vu0_q saved[1], where;
            if ((area->f2 ^ 1) & 1) continue;
            if (area->f0 == 5) continue;
            if (func_0048B688(area, point, &where)) {
                vu0_q delta, product, weight;
                vu0_q d = vu0_sub_xyz(*point, area->f10);
                product = vu0_mul(d, d); weight = fresh_ones();
                __asm__("vadday.x ACC, %0, %0y" : : "j"(product)); __asm__("vmaddz.x %0, %1, %2z" : "=j"(d) : "j"(weight), "j"(product));
                saved[0] = d;
                if (vu0_read_x(d) < inside) {
                    best = i; outside = 0.0f; inside = vec_x(d); saved[0] = d;
                }
            } else if (0.0f < outside) {
                f32 d = func_0048B580(area, point, &where);
                if (d < outside) {
                    outside = d;
                    best = i;
                }
            }
        }
        if (distance != 0) *distance = 0.0f < outside ? sqrt_asm(outside) : 0.0f;
    return best;
}
