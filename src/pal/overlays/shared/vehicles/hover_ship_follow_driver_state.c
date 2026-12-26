/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void hover_ship_move_and_collide(void *);
extern void hover_ship_move_ridden(void *);
extern void vehicle_eject_fallen_riders(f32, void *);
extern f32 angle_spring_step(f32, f32 *, f32 *, f32, f32, f32, s32);
extern f32 angle_distance(f32, f32);
extern f32 angle_approach_directed(f32, f32, f32 *, s32);

static __inline__ vu0_q len_x(vu0_q *saved, vu0_q sum, vu0_q squared) {
    __asm__ __volatile__("vsqrt Q, %2x\n\tsqc2 %2, %1\n\tvwaitq\n\tvaddq.x %0, $vf0, Q" : "+j"(squared), "=m"(*saved) : "j"(sum));
    return squared;
}

#define SC(o, v, a) { f32 q = (a) / 10.0f; s64 bits = *(s32 *)&q; vu0_q f; o = v; __asm__("qmtc2 %2, %1\n\tvmulx.xyz %0, %0, %1x" : "+j"(o), "=&j"(f) : "r"(bits)); }

// eases a hover vehicle that is not driven locally towards its driver's or received position and yaw
void hover_ship_follow_driver_state(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *vehicle = *(u8 **)(vars + 0x170);
    u8 *driver;
    vu0_q scratch[2];
    vu0_q offset, pos;
    f32 len, pull, turn;

    if (*(s32 *)(vehicle + 0x2D8) & 2) {
        vu0_q ones, delta, sum, squared;
        ones = vu0_ones();
        delta = vu0_sub_xyz(*(vu0_q *)(vehicle + 0xB0), *(vu0_q *)(moby + 0x10));
        *(vu0_q *)(vars + 0x2A0) = delta;
        *(vu0_q *)(vehicle + 0x250) = delta;
        squared = vu0_square(*(vu0_q *)(vars + 0x2A0));
        sum = vu0_sum_xyz(squared, ones);
        scratch[1] = len_x(&scratch[0], sum, squared);
        *(f32 *)(vehicle + 0x2F0) = vu0_read_x(scratch[1]);
        if (*(f32 *)(vehicle + 0x2F0) < 0.002f) {
            *(f32 *)(vehicle + 0x2F0) = 0.0f;
        }
        hover_ship_move_and_collide(moby);
        vehicle_eject_fallen_riders(50.0f, vehicle);
        angle_spring_step(*(f32 *)(vehicle + 0x220), (f32 *)(moby + 0xF0), (f32 *)(vehicle + 0x260), 0.0029321532f, 0.014400001f, 0.20943952f, 0);
        angle_spring_step(*(f32 *)(vehicle + 0x224), (f32 *)(moby + 0xF4), (f32 *)(vehicle + 0x264), 0.0029321532f, 0.014400001f, 0.20943952f, 0);
        angle_spring_step(*(f32 *)(vehicle + 0x228), (f32 *)(moby + 0xF8), (f32 *)(vehicle + 0x268), 0.0029321532f, 0.014400001f, 0.20943952f, 0);
        return;
    }
    driver = *(u8 **)(vehicle + 0x2B8);
    if (driver != 0 && driver[0x266D] == 0 && (*(s32 *)(*(u8 **)(driver + 0x2F28) + 0x14) & 4)) {
        vu0_q ones, diff, sum, squared;
        ones = vu0_ones();
        diff = vu0_sub_xyz(*(vu0_q *)(driver + 0x3A20), *(vu0_q *)(moby + 0x10));
        offset = vu0_copy(diff);
        squared = vu0_square(offset);
        sum = vu0_sum_xyz(squared, ones);
        scratch[1] = len_x(&scratch[0], sum, squared);
        len = vu0_read_x(scratch[1]);
        pull = 0.0f;
        if (len < 1.5f) {
            pull = 1.0f;
        } else if (len < 3.0f) {
            pull = 1.75f;
        } else if (len < 5.0f) {
            pull = 2.5f;
        }
        if (0.0f < pull) {
            SC(offset, diff, pull)
        }
        pos = vu0_add_xyz(*(vu0_q *)(moby + 0x10), offset);
        *(vu0_q *)(moby + 0x10) = pos;
        *(f32 *)(vars + 0x17C) = vec_z(pos);
        len = angle_distance(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x228));
        turn = 10.0f;
        if (0.7853982f < len) {
            turn = 120.0f;
        }
        angle_approach_directed(*(f32 *)(driver + 0x3A58), turn * 0.017453292f * 0.020000001f, (f32 *)(moby + 0xF8), 0);
    } else {
        offset = vu0_sub_xyz(*(vu0_q *)(vehicle + 0x210), *(vu0_q *)(moby + 0x10));
        offset = vu0_scale_xyz(offset, vu0_const_x(0x3DCCCCCD));
        pos = vu0_add_xyz(*(vu0_q *)(moby + 0x10), offset);
        *(vu0_q *)(moby + 0x10) = pos;
        *(f32 *)(vars + 0x17C) = vec_z(pos);
        len = angle_distance(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x228));
        turn = 10.0f;
        if (0.7853982f < len) {
            turn = 120.0f;
        }
        angle_approach_directed(*(f32 *)(vehicle + 0x228), turn * 0.017453292f * 0.020000001f, (f32 *)(moby + 0xF8), 0);
    }
    hover_ship_move_ridden(moby);
}
