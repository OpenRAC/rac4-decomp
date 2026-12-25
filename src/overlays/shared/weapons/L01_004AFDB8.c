/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    vu0_q step;
    vu0_q position;
    u8 pad20[0xD0];
    f32 angle;
} Part;

extern f32 angle_add(f32, f32);
extern void func_L01_004B0360(Part *);
extern void moby_update_bounds(Part *);

/* Turns a part and keeps it at its place beside the object. */
void func_L01_004AFDB8(Moby *moby, Part *part) {
    vu0_q step, way;

    part->angle = angle_add(part->angle, 0.034906589f);
    step = vu0_scale_xyz(vu0_scale_xyz(part->step, vu0_const_x(0x3F800000)), vu0_const_x(0x3A800000));
    way = vu0_sub_xyz(moby->position, step);
    part->position = vu0_add_xyz(part->position, way);
    part->position = vu0_add_z(part->position, vu0_float_x(vec_w(step) * 0.0009765625f));
    func_L01_004B0360(part);
    moby_update_bounds(part);
}
