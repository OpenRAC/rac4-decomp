/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x20];
    s32 sound;
} Comet;

typedef struct {
    u8 pad0[0xAC];
    Comet *comet;
} Moby;

extern s32 D_00221218;
extern f32 D_00222B8C;
extern s32 D_002239D0;
extern vu0_q D_002301C0;
extern s32 func_00472560(s32);
extern void func_L01_0042A388(vu0_q *);
extern void func_L01_0042A578(Moby *);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern f32 func_00472630(f32, f32);
extern s32 func_00472590(s32, s32);
extern u8 *func_00494078(vu0_q *, vu0_q *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L01_0042A860(vu0_q *);

/* A vector resized to a length. */
static __inline__ vu0_q resized(const vu0_q *v, f32 length) {
    return vu0_resize_own(*v, length);
}

/* Adds a vector onto a point. */
static __inline__ void add_to(vu0_q *a, vu0_q b) {
    *a = vu0_add_xyz(*a, b);
}

/* Moves a point some way toward another. */
static __inline__ vu0_q moved(const vu0_q *from, vu0_q to, f32 length) {
    vu0_q position = *from;
    vu0_q way = vu0_sub_xyz(to, position);

    add_to(&position, resized(&way, length));
    return position;
}

/* Updates a comet: moves along as many times as the frame rate asks, then throws a spark from a point
 * toward the camera. spot is read before it is set, as on the disc: only its w is left. */
void func_L01_0042A9D0(Moby *moby) {
    Comet *comet = moby->comet;
    s32 count = D_00221218;
    vu0_q spot, velocity, position;
    f32 elevation, heading, size;
    f32 x, y, z;
    s32 i;

    if (D_00222B8C > 0.7f && D_00222B8C < 0.85f) {
        count--;
    } else if (D_00222B8C > 0.85f) {
        count -= 2;
    }
    for (i = 0; i < count; i++) {
        if (func_00472560(4)) {
            func_L01_0042A388(&comet->position);
        } else if (comet->sound >= 0) {
            func_L01_0042A578(moby);
            comet->sound = -1;
        }
    }
    elevation = func_004725D8(-0.9599311f, -1.3962634f);
    heading = func_00472690();
    velocity = func_004FE850(&D_002239D0, func_004725D8(0.0f, 0.5f) * 0.016666668f, heading, elevation);
    position = moved(&comet->position, D_002301C0, 0.15f);
    x = vec_x(position);
    size = func_004725D8(30000.0f, 60000.0f);
    x += func_00472630(0.0f, 0.15f);
    spot = vu0_set_x(spot, vu0_float_x(x));
    y = vec_y(position) + func_00472630(0.0f, 0.15f);
    spot = vu0_set_y(spot, vu0_float_x(y));
    z = vec_z(position) + func_00472630(0.0f, 0.15f);
    spot = vu0_set_z(spot, vu0_float_x(z));
    func_00494078(&spot, &velocity, 0x4F93E5FF, 0x102434EE, size, 0.0f, func_00472590(10, 20), 1, -1, -1, 1);
    func_L01_0042A860(&comet->position);
}
