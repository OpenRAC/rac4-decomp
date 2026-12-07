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

extern Player D_00308C80[];
extern u8 D_0021DEB9;

extern s32 func_00505B20(void);
extern f32 func_00454158(f32);
extern f32 func_00454140(f32);

/* Converts (x, y) into the player's view: moved by its origin, divided by its scale, turned by minus its
 * angle, the second axis scaled by -1.33333, the first mirrored when D_0021DEB9 is set, then moved by its
 * offset. */
void func_004AB800(f32 *out, f32 x, f32 y) {
    s32 ctx = func_00505B20();
    f32 dx;
    f32 dy;
    f32 s;
    f32 c;

    dx = (x - D_00308C80[ctx].originX) / D_00308C80[ctx].scale;
    dy = (y - D_00308C80[ctx].originY) / D_00308C80[ctx].scale;
    s = func_00454158(-D_00308C80[ctx].angle);
    c = func_00454140(-D_00308C80[ctx].angle);
    out[0] = dx * c + dy * s;
    out[1] = (dy * c - dx * s) * -1.33333f;
    if (D_0021DEB9 != 0) {
        out[0] = -out[0];
    }
    out[0] += D_00308C80[ctx].offsetX;
    out[1] += D_00308C80[ctx].offsetY;
}
