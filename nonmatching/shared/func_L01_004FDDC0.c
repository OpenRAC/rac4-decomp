/* cflags: -mvu0-use-vf0-vf2 */
/* NTSC-U: SIZE ours 192 / disc 200.
 * Separate vector operations improve the aligned history updates. The scalar
 * counter operations and lane arguments still do not interleave with the VU0
 * square-root sequence as in retail.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_004FDDC0 nonmatching/shared/func_L01_004FDDC0.c --diff
 */
#include "vu0.h"

extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);

/* Store the new direction angles in the next slot of a two-entry history. */
void func_L01_004FDDC0(void *unused, u8 *state, vu0_q direction)
{
    vu0_q squared, vector, sum;
    vu0_q root;
    vu0_q length;
    u8 slot;
    f32 angle;

    __asm__("qmtc2 %1, %0" : "=j"(vector) : "r"(direction));
    state[0x26E] = 60;
    slot = state[0x26F];
    __asm__("vmul.xyzw %0, %1, %1" : "=j"(sum) : "j"(vector));
    __asm__("vaddy.x %0, %0, %0y" : "+j"(sum));
    ++slot;
    state[0x26F] = slot & 1;
    __asm__("sqc2 %1, %0" : "=m"(squared) : "j"(sum));
    slot = state[0x26F];
    state[0x282 + slot] = 60;
    __asm__("vsqrt Q, %0x\n\tvwaitq\n\tvaddq.x %0, $vf0, Q" : "+j"(sum));
    __asm__("qmfc2 %0, %1" : "=r"(length) : "j"(sum));
    __asm__("sqc2 %1, %0" : "=m"(root) : "j"(sum));
    angle = func_004539F0(vec_x(length), vec_z(direction));
    ((f32 *)(state + 0x284))[state[0x26F]] = angle;
    angle = func_004539F0(vec_x(direction), vec_y(direction));
    angle = func_00453B58(*(f32 *)(state + 0x22C), angle);
    ((f32 *)(state + 0x28C))[state[0x26F]] = angle;
}
