/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern s32 func_L01_004E7F28(void *, void *);
extern void func_L01_004E7800(void *, void *);
extern f32 angle_distance(f32, f32);
extern f32 angle_approach_directed(f32, f32, f32 *, s32);

/* Takes the square root of the x lane of a sum on the vector unit, using a stack slot. */
static __inline__ vu0_q len_x(vu0_q *saved, vu0_q sum, vu0_q squared) {
    __asm__ __volatile__("vsqrt Q, %2x\n\tsqc2 %2, %1\n\tvwaitq\n\tvaddq.x %0, $vf0, Q" : "+j"(squared), "=m"(*saved) : "j"(sum));
    return squared;
}


/* Scales x, y and z of a vector by a factor given as float bits. */
static __inline__ vu0_q scale_k(vu0_q v, s64 bits) {
    vu0_q f;
    __asm__("qmtc2 %2, %1\n\tvmulx.xyz %0, %0, %1x" : "+j"(v), "=&j"(f) : "r"(bits));
    return v;
}

/* Eases the legs moby and the aim angles of a walker toward the remote driver's values, or
   toward the received state. */
void func_L01_004ECD78(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *vehicle;
    u8 *driver;
    vu0_q scratch[2];
    vu0_q offset, pos;
    f32 distance, pull, turn;

    if (func_L01_004E7F28(moby, vars)) {
        return;
    }
    vehicle = *(u8 **)(vars + 0x2E0);
    if (*(s32 *)(vehicle + 0x2D8) & 2) {
        return;
    }
    driver = *(u8 **)(vehicle + 0x2B8);
    if (driver != 0 && driver[0x266D] == 0 && (*(s32 *)(*(u8 **)(driver + 0x2F28) + 0x14) & 4)) {
        if (*(u8 **)(vars + 0x2F4) != 0) {
            vu0_q ones, diff, sum, squared;
            ones = vu0_ones();
            diff = vu0_sub_xyz(*(vu0_q *)(driver + 0x3A20), *(vu0_q *)(moby + 0x10));
            offset = vu0_copy(diff);
            squared = vu0_square(offset);
            sum = vu0_sum_xyz(squared, ones);
            scratch[1] = len_x(&scratch[0], sum, squared);
            distance = vu0_read_x(scratch[1]);
            pull = 0.0f;
            if (distance < 1.5f) {
                pull = 1.0f;
            } else if (distance < 3.0f) {
                pull = 1.75f;
            } else if (distance < 5.0f) {
                pull = 2.5f;
            }
            if (0.0f < pull) {
                offset = vu0_scale_f(diff, pull / 10.0f);
            }
            pos = vu0_add_xyz(*(vu0_q *)(*(u8 **)(vars + 0x2F4) + 0x10), offset);
            *(vu0_q *)(*(u8 **)(vars + 0x2F4) + 0x10) = pos;
        }
        *(f32 *)(vehicle + 0x204) = *(f32 *)(vars + 0x1E0);
        *(f32 *)(vehicle + 0x208) = *(f32 *)(vars + 0x1C0);
        distance = angle_distance(*(f32 *)(vars + 0x1C0), *(f32 *)(driver + 0x3A58));
        turn = 10.0f;
        if (0.7853982f < distance) {
            turn = 120.0f;
        }
        angle_approach_directed(*(f32 *)(driver + 0x3A58), turn * 0.017453292f * 0.016666668f, (f32 *)(vars + 0x1C0), 0);
        distance = angle_distance(*(f32 *)(vars + 0x1E0), *(f32 *)(vehicle + 0x224));
        turn = 10.0f;
        if (0.7853982f < distance) {
            turn = 120.0f;
        }
        angle_approach_directed(*(f32 *)(driver + 0x3A54), turn * 0.017453292f * 0.016666668f, (f32 *)(vars + 0x1E0), 0);
    } else {
        if (*(u8 **)(vars + 0x2F4) != 0) {
            offset = vu0_sub_xyz(*(vu0_q *)(vehicle + 0x210), *(vu0_q *)(moby + 0x10));
            pos = *(vu0_q *)(*(u8 **)(vars + 0x2F4) + 0x10);
            offset = scale_k(offset, 0x3DCCCCCD);
            pos = vu0_add_xyz(pos, offset);
            *(vu0_q *)(*(u8 **)(vars + 0x2F4) + 0x10) = pos;
        }
        distance = angle_distance(*(f32 *)(vars + 0x2F8), *(f32 *)(vehicle + 0x228));
        turn = 10.0f;
        if (0.7853982f < distance) {
            turn = 120.0f;
        }
        angle_approach_directed(*(f32 *)(vehicle + 0x228), turn * 0.017453292f * 0.016666668f, (f32 *)(vars + 0x2F8), 0);
        distance = angle_distance(*(f32 *)(vars + 0x2FC), *(f32 *)(vehicle + 0x224));
        turn = 10.0f;
        if (0.7853982f < distance) {
            turn = 120.0f;
        }
        angle_approach_directed(*(f32 *)(vehicle + 0x224), turn * 0.017453292f * 0.016666668f, (f32 *)(vars + 0x2FC), 0);
    }
    func_L01_004E7800(moby, vars);
}
