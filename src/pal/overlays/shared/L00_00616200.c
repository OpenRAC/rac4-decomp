/* cflags: -G0 */
#include "common.h"
#include "vu0.h"

typedef struct Vars {
    f32 x0;
    f32 x4;
    f32 x8;
    s32 xC;
    f32 x10;
    f32 x14;
    s16 x18;
    s16 x1A;
    s16 x1C;
} Vars;

extern u8 *D_00276924;

extern u8 *func_00491450(s32);
extern s32 func_00472560(s32);

// Takes a particle of type 0x43 from func_00491450 and fills it: position from pos, colour arg4 | 0x409B9B00,
// bytes 0x44 and 0x48, 52500 at +0xC, a random byte 0..0xFF, the frame count at +0xA, the byte 0 or 1 of
// D_00276924 by mode, and vars: value, the two scales, mode, a fade step 127 / frames (mode 0) and the
// velocity when one is given.
u8 *func_L00_00616200(s32 value, vu0_q *pos, s32 frames, s32 mode, s32 colour, vu0_q *vel, f32 a, f32 b) {
    u8 *p = func_00491450(0x43);
    Vars *vars;

    if (p != NULL) {
        *(vu0_q *)(p + 0x10) = *pos;
        vars = (Vars *)(p + 0x20);
        vars->xC = value;
        vars->x10 = a;
        vars->x14 = b;
        p[1] = 0;
        *(s32 *)(p + 4) = colour | 0x409B9B00;
        p[9] = 0x44;
        p[3] = 0x48;
        *(f32 *)(p + 0xC) = 52500.0f;
        p[8] = func_00472560(0xFF);
        vars->x1C = mode;
        vars->x18 = 0;
        if (mode == 0) {
            p[2] = D_00276924[0];
        } else {
            p[2] = D_00276924[1];
        }
        if (mode == 0) {
            vars->x1A = 127.0f / frames;
        }
        if (vel != NULL) {
            vec_unpack(&vars->x0, *vel);
        }
        *(s16 *)(p + 0xA) = frames;
    }
    return p;
}
