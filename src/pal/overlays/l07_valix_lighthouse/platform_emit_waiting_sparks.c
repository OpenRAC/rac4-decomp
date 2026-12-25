/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q frame[3];
} Moby;

s32 D_L07_002220C0 = 1;
f32 D_L07_002220C4 = 0.3f;
f32 D_002220C8 = -5.0f;
f32 D_L07_002220CC = 5.0f;
f32 D_L07_002220D0 = -0.2f;
f32 D_L07_002220D4 = 0.3f;
f32 D_L07_002220D8 = 0.5f;
extern s32 D_00223630[2];
extern vu0_q D_0022CC00;
extern u8 D_003A5698[];
extern vu0_q func_004784B8(f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E40(s32);
extern u8 *func_L07_0056D620(vu0_q *, vu0_q *, void *, s32, s32);

/* A quadword of the same two words twice. */
static __inline__ vu0_q all(vu0_q pair) {
    return pcpyld_asm(pair, pair);
}

static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

static __inline__ void set_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

static __inline__ void add_to(vu0_q *v, vu0_q offset) {
    *v = vu0_add_xyz(*v, offset);
}

/* Throws a number of sparks from a nozzle of an object, a little way from it towards the camera. */
void platform_emit_waiting_sparks(Moby *moby) {
    vu0_q velocity = all(vu0_pair_const_q(0, 0));
    vu0_q position;
    vu0_q camera_offset;
    s32 i;

    position = vu0_turn(*(vu0_q *)&D_00223630, moby->frame);
    position = vu0_add_xyz(moby->position, position);
    camera_offset = vu0_sub_xyz(D_0022CC00, position);
    camera_offset = vu0_resize_at(&camera_offset, D_L07_002220D8);
    add_to(&position, camera_offset);
    for (i = 0; i < D_L07_002220C0; i++) {
        s32 kind;

        position = func_004784B8(D_L07_002220C4);
        set_x(&velocity, func_00472EB8(D_002220C8, D_L07_002220CC) * 0.020000001f);
        set_y(&velocity, func_00472EB8(D_002220C8, D_L07_002220CC) * 0.020000001f);
        set_z(&velocity, func_00472EB8(D_L07_002220D0, D_L07_002220D4) * 0.020000001f);
        kind = func_00472E40(2);
        func_L07_0056D620(&position, &velocity, D_003A5698, kind, func_00472E40(3) - 1);
    }
}
