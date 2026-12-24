/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Moby;
typedef struct {
    u8 pad0[0xA8];
    f32 fA8;
} Hero;
typedef struct {
    u8 pad0[3];
    u8 f3;
} Particle;

extern Hero *D_003660F8[];
extern f32 func_004725D8(f32, f32);
extern Particle *func_00492B90(vu0_q *, vu0_q *, s32, f32, f32);
extern void func_004EA1C8(vu0_q *, vu0_q *, s32);

/* Throws one spark from the object, straight away from the ground below it. drift is read before it is set, as on the disc: x, y, z and w are set one by one. */
void func_L01_00499E68(Moby *moby) {
    vu0_q place, drift;
    f32 part;
    Particle *spark;

    func_004EA1C8(&moby->pos, &place, 0);
    place = vu0_resize_copy(place, -1.0f);
    place = vu0_add_xyz(moby->pos, place);
    part = func_004725D8(-1.0f, 1.0f);
    drift = vu0_set_x(drift, vu0_float_x(part));
    part = func_004725D8(-1.0f, 1.0f);
    drift = vu0_set_y(drift, vu0_float_x(part));
    part = func_004725D8(0.5f, 1.0f);
    drift = vu0_set_z(drift, vu0_float_x(part));
    drift = vu0_set_w(drift, vu0_w_bits(0));
    part = func_004725D8(0.0033333336f, 0.010000001f);
    drift = vu0_resize_copy(drift, part);
    spark = func_00492B90(&place, &drift, 0x8805A182, func_004725D8(0.05f, 0.15f) * 210000.0f, vu0_load_f(&(*D_003660F8)->fA8) + 1.0f);
    if (spark) {
        spark->f3 = 0x44;
    }
}
