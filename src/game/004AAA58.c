/* cflags: @divpad */
#include "common.h"

typedef struct {
    u8 pad0[0x11C];
    f32 originX;
    f32 originY;
    f32 offsetX;
    f32 offsetY;
    u8 pad12C[0x13C - 0x12C];
    f32 angle;
    f32 scale;
    u8 pad144[8];
    s32 flags;
    u8 pad150[0x20];
} Player;

extern Player D_00308B80[];
extern u8 D_0021DE31;

extern s32 func_00505B20(void);
extern f32 func_00453940(f32);
extern f32 func_00453928(f32);

/* Transform a point to the player's view, including the optional horizontal mirror. */
void func_004AAA58(f32 *out, f32 x, f32 y) {
    s32 ctx = func_00505B20();
    f32 dx;
    f32 dy;
    f32 s;
    f32 c;

    dx = (x - D_00308B80[ctx].originX) / D_00308B80[ctx].scale;
    dy = (y - D_00308B80[ctx].originY) / D_00308B80[ctx].scale;
    s = func_00453940(-D_00308B80[ctx].angle);
    c = func_00453928(-D_00308B80[ctx].angle);
    out[0] = dx * c + dy * s;
    out[1] = (dy * c - dx * s) * -1.33333f;
    if (D_0021DE31 != 0) {
        out[0] = -out[0];
    }
    out[0] += D_00308B80[ctx].offsetX;
    out[1] += D_00308B80[ctx].offsetY;
}
