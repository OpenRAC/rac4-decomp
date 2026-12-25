/* Not matching yet: BYTES 10/528 (4 words differ) (tools/try_func.py func_0042B4F0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

/* A collision shape: a capsule from start to end with the radius in start's w. */
typedef struct {
    vu0_q start;
    vu0_q end;
} Shape;

extern s32 D_002212B0[2];
extern s32 func_0046C590(void *, s32);
extern s32 func_00472560(s32);
extern f32 func_004725D8(f32, f32);
extern void func_00472798(vu0_q *, f32, f32);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern vu0_q func_00477B90(f32);
extern void *func_004952F8(vu0_q *, void *, s32, u8, f32, f32);

static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

static __inline__ vu0_q point(vu0_q v) { return vu0_set_w(v, vu0_unit_r()); }
static __inline__ vu0_q mix(vu0_q from, vu0_q to, f32 t) { return vu0_lerp_xyz(from, vu0_set_w(to, vu0_unit_r()), vu0_float_x(t)); }
static __inline__ void mix_to(vu0_q *out, vu0_q *from, vu0_q *to, f32 t) { *to = vu0_set_w(*to, vu0_unit_r()); *out = vu0_lerp_xyz(*from, *to, vu0_float_x(t)); }
static __inline__ vu0_q mix2(vu0_q from, vu0_q to, f32 f) { vu0_q t = vu0_float_x(f); to = point(to); return vu0_lerp_xyz(from, to, t); }
static __inline__ vu0_q mix3(const vu0_q *from, const vu0_q *to, f32 f) { return vu0_lerp_xyz(*from, point(*to), vu0_float_x(f)); }
/* Five times over, throws one particle from a random place in each collision shape of the moby. */
void func_0042B4F0(Moby *moby) {
    f32 light = func_00473FE8(moby->position, 0, 0, 0.5f, 32.0f);
    s32 count = func_0046C590(moby, 0);
    s32 pass, i;

    for (pass = 0; pass < 5; pass++) {
        if (count != 0) {
            Shape *shape = (Shape *)0x70000000;

            for (i = 0; i < count; i++, shape++) {
                vu0_q start = shape->start;
                f32 radius = vec_w(start);

                if (radius == 0.0f) {
                    vu0_q place, offset;
                    f32 size;

                    copy(&place, start);
                    place = vu0_set_w(place, vu0_unit_r());
                    func_00472798(&offset, 0.0f, radius);
                    place = vu0_add_xyz(place, offset);
                    size = func_004725D8(0.7f, 1.0f) * radius;
                    func_004952F8(&place, D_002212B0, 150, func_00472560(2), size, light);
                } else {
                    vu0_q place, offset; vu0_q from, to, t, vary; s32 acc; f32 f;
                    f32 size;
                    from = start; to = shape->end; from = vu0_set_w(from, vu0_unit_r());
                    t = vu0_from_float(func_004725D8(0.0f, 1.0f)); to = point(to); place = vu0_lerp_xyz(from, to, t);
                    offset = func_00477B90(radius * 0.4f);
                    place = vu0_add_xyz(place, offset);
                    size = func_004725D8(0.7f, 1.0f) * radius;
                    func_004952F8(&place, D_002212B0, 150, func_00472560(2), size, light);
                }
            }
        }
    }
}
