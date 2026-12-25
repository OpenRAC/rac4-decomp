/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

/* A collision shape: a sphere, or a capsule from start to end when end has a w. */
typedef struct {
    vu0_q start;
    vu0_q end;
} Shape;

extern s32 D_L00_00222390[2];
extern s32 func_0046CE70(void *, s32);
extern s32 func_00472E40(s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00473078(vu0_q *, f32, f32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern vu0_q func_004784B8(f32);
extern void *func_00495A48(vu0_q *, void *, s32, u8, f32, f32);

static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Five times over, throws one particle from a random place in each collision shape of the moby. */
void func_0042B638(Moby *moby) {
    f32 light = collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f);
    s32 count = func_0046CE70(moby, 0);
    s32 pass, i;

    for (pass = 0; pass < 5; pass++) {
        if (count != 0) {
            Shape *shape = (Shape *)0x70000000;

            for (i = 0; i < count; i++, shape++) {
                vu0_q start = shape->start;
                vu0_q end = shape->end;
                f32 radius = vec_w(start);

                if (vec_w(end) == 0.0f) {
                    vu0_q place, offset;
                    f32 size;

                    copy(&place, start);
                    place = vu0_set_w(place, vu0_unit_r());
                    func_00473078(&offset, 0.0f, radius);
                    place = vu0_add_xyz(place, offset);
                    size = func_00472EB8(0.7f, 1.0f) * radius;
                    func_00495A48(&place, D_L00_00222390, 125, func_00472E40(2), size, light);
                } else {
                    vu0_q place, offset;
                    f32 size;
                    vu0_q from = start;
                    vu0_q to = end;

                    from = vu0_set_w(from, vu0_unit_r());
                    to = vu0_set_w(to, vu0_unit_r());
                    place = vu0_lerp_xyz(from, to, vu0_float_x(func_00472EB8(0.0f, 1.0f)));
                    offset = func_004784B8(radius * 0.4f);
                    place = vu0_add_xyz(place, offset);
                    size = func_00472EB8(0.7f, 1.0f) * radius;
                    func_00495A48(&place, D_L00_00222390, 125, func_00472E40(2), size, light);
                }
            }
        }
    }
}
