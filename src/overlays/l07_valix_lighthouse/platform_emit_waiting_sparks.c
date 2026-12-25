/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q frame[3];
} Moby;

s32 D_00222010 = 1;
f32 D_00222014 = 0.3f;
f32 D_00222018 = -5.0f;
f32 D_0022201C = 5.0f;
f32 D_00222020 = -0.2f;
f32 D_00222024 = 0.3f;
f32 D_00222028 = 0.5f;
extern s32 D_002235B0[2];
extern vu0_q D_0022CB80;
extern u8 D_003A5778[];
extern vu0_q func_00477B90(f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 *func_L07_00569A60(vu0_q *, vu0_q *, void *, s32, s32);

/* A quadword of the same two words twice. */
static __inline__ vu0_q all(vu0_q pair) {
    return pcpyld_asm(pair, pair);
}

/* Sets the x of the vector. */
static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

/* Sets the y of the vector. */
static __inline__ void set_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

/* Sets the z of the vector. */
static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* Adds the x, y and z of offset to the vector. */
static __inline__ void add_to(vu0_q *v, vu0_q offset) {
    *v = vu0_add_xyz(*v, offset);
}

/* Throws a number of sparks from a nozzle of an object, a little way from it towards the camera. */
void platform_emit_waiting_sparks(Moby *moby) {
    vu0_q velocity = all(vu0_pair_const_q(0, 0));
    vu0_q position;
    vu0_q camera_offset;
    s32 i;

    position = vu0_turn(*(vu0_q *)&D_002235B0, moby->frame);
    position = vu0_add_xyz(moby->position, position);
    camera_offset = vu0_sub_xyz(D_0022CB80, position);
    camera_offset = vu0_resize_at(&camera_offset, D_00222028);
    add_to(&position, camera_offset);
    for (i = 0; i < D_00222010; i++) {
        s32 kind;

        position = func_00477B90(D_00222014);
        set_x(&velocity, rand_range(D_00222018, D_0022201C) * 0.016666668f);
        set_y(&velocity, rand_range(D_00222018, D_0022201C) * 0.016666668f);
        set_z(&velocity, rand_range(D_00222020, D_00222024) * 0.016666668f);
        kind = rand_below(2);
        func_L07_00569A60(&position, &velocity, D_003A5778, kind, rand_below(3) - 1);
    }
}
