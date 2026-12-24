/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    u8 pad10[0x20 - 0x10];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    void *fAC;
} Moby;

typedef struct {
    u8 pad0[0x6C];
    Moby *f6C;
} Vars;

typedef struct {
    u8 pad0[0x5C];
    Moby *f5C;
} Part;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    Moby *f20;
} Hit;

extern Hit D_00243800[];
extern Moby *D_00247800[];
extern vu0_q D_00395410[];
extern Moby *D_003954B0[];

extern s32 func_L00_005A7230(vu0_q *, f32, s32, Moby *, void *);
extern s32 func_L01_00414C28(Moby *);
extern f32 func_L01_00414C58(vu0_q, vu0_q, vu0_q, vu0_q *);
extern Part *func_004765F0(Moby *);
extern s32 func_00442EC0(vu0_q *, vu0_q *, s32, Moby *, s32, Hit *);

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved);
}

static __inline__ vu0_q between(const vu0_q *a, const vu0_q *b) {
    return vu0_sub_xyz(*b, *a);
}

/* v with its w scaled by k. */
static __inline__ vu0_q scale_w(vu0_q v, vu0_q k) {
    __asm__("vmulx.w %0, %0, %1x" : "+j"(v) : "j"(k));
    return v;
}

/* The bounding sphere of a moby, its radius in w. */
static __inline__ vu0_q sphere_of(const Moby *moby) {
    vu0_q sphere = moby->f0;

    sphere = vu0_scale_xyz(sphere, vu0_lit_x(0.0009765625f));
    return scale_w(sphere, vu0_lit_x(0.0009765625f));
}

/* Lists up to ten mobys that a segment touches, each with its closest point on the segment, and returns their number.
 * The search for a moby that the list already has changes nothing: its continue only ends a step of the search. */
s32 func_L01_00414D30(Moby *moby, vu0_q from, vu0_q to) {
    Vars *vars = moby->fAC;
    s32 n;
    s32 count;
    s32 i;
    s32 k;
    s32 j;
    Hit *hits;
    f32 radius;
    vu0_q sphere = vu0_scale_xyz(between(&from, &to), vu0_lit_x(0.5f));

    radius = vu0_read_x(length(sphere));
    sphere = vu0_add_xyz(sphere, from);
    count = func_L00_005A7230(&sphere, radius, 0x81, moby, NULL);
    n = 0;
    for (i = 0; i < count; i++) {
        Moby *target = D_00247800[i];

        if (!func_L01_00414C28(target) && n < 10) {
            vu0_q nearest;
            f32 size;
            f32 reach;
            f32 distance;
            Part *part;

            sphere = sphere_of(target);
            size = vec_w(sphere);
            reach = size * size;
            distance = func_L01_00414C58(sphere, from, to, &nearest);
            part = func_004765F0(target);
            if (part != NULL && part->f5C != NULL && part->f5C->f20 != 0xFE && part->f5C->f20 != 0xFD) {
                vu0_q other;
                f32 second;
                f32 d;

                sphere = sphere_of(part->f5C);
                size = vec_w(sphere) * 0.3f;
                second = size * size;
                d = func_L01_00414C58(sphere, from, to, &other);
                if (d < distance) {
                    reach = second;
                    distance = d;
                    nearest = other;
                }
            }
            if (distance <= reach) {
                D_003954B0[n] = target;
                D_00395410[n] = nearest;
                n++;
            }
        }
    }
    hits = D_00243800;
    count = func_00442EC0(&from, &to, 0, vars->f6C, 0, hits);
    for (k = 0; k < count; k++) {
        Moby *target = hits[k].f20;

        if (!func_L01_00414C28(target) && n < 10) {
            for (j = 0; j < n; j++) {
                if (D_003954B0[j] == target) {
                    continue;
                }
            }
            D_003954B0[n] = target;
            D_00395410[n] = hits[k].f0;
            n++;
        }
    }
    return n;
}
