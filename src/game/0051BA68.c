/* cflags: -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Stick;

extern f32 func_004539F0(f32, f32);
extern f32 func_00475D98(void *, void *, f32, f32, f32, f32, s32);
extern void func_0051B730(u8 *, f32, f32, f32);

/* Turns the hero's yaw, within his own frame, towards the stick direction with the given spring. */
void func_0051BA68(u8 *hero, f32 gain, f32 damping, f32 cap, s32 mode) {
    Stick stick;
    f32 turn;
    f32 yaw;

    {
        vu0_q *matrix = (vu0_q *)(hero + 0x60);
        vu0_q aim = *(vu0_q *)(hero + 0x1790);
        *(vu0_q *)&stick = vu0_turn4(aim, matrix);
    }
    yaw = func_004539F0(vec_x(*(vu0_q *)&stick), vec_y(*(vu0_q *)&stick));
    turn = 0.0f;
    *(f32 *)(hero + 0x17A8) = func_00475D98(&turn, hero + 0x17A4, yaw, gain, damping, cap, mode);
    func_0051B730(hero, 0.0f, 0.0f, turn);
}
