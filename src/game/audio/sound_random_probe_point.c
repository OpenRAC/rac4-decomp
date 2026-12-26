/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

extern vu0_q camera_position;
extern vu0_q coll_hit_point;
extern s32 D_001D2244[];
extern void vector_random_speed(vu0_q *, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);

static __inline__ void add(vu0_q *d, vu0_q *a, vu0_q *b) {
    vu0_q vb = *b;
    vu0_q va = *a;
    *d = vu0_add_xyz(va, vb);
}
static __inline__ vu0_q scale(vu0_q v, s32 bits) {
    vu0_q r;
    vu0_q f;
    __asm__("qmtc2 %2, %1\n\tvmulx.xyz %0, %0, %1x" : "=j"(r), "=&j"(f) : "r"(bits), "0"(v));
    return r;
}

/* Turns an offset into a random point around the centre (the default one when none is given); when the way there is blocked, moves it three quarters of the way to the other point instead. */
void sound_random_probe_point(vu0_q *point, vu0_q *center) {
    vu0_q *c = center ? center : &camera_position;
    vector_random_speed(point, 0.5f, 6.0f);
    add(point, point, c);
    if (coll_test_line(c, point, 0x82, D_001D2244[0], 0) != 0) {
        vu0_q d = *c;
        vu0_q delta = vu0_sub_xyz(coll_hit_point, d);
        *point = delta;
        *point = scale(*point, 0x3F400000);
        add(point, point, c);
    }
}
