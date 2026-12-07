/* cflags: @divpad */
#include "common.h"

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} State;

typedef struct {
    u8 pad0[0x13C];
    f32 angle;
    f32 scale;
    u8 pad144[8];
    s32 flags;
    u8 pad150[0x20];
} Player;

extern State D_00308C60;
extern Player D_00308C80[];
extern u8 D_0021DEB9;

extern s32 func_00505B20(void);
extern void func_004AB800(f32 *out, f32 x, f32 y);
extern s32 func_005052D0(s32 handle, f32 a, f32 b);
extern s32 func_00506978(s32 handle, f32 a, f32 b);
extern s32 func_00504B90(u32 id, f32 amount);

/* Places widget 0x70008 at the converted position of D_00308C60, scales it by D_00308C60's size over the
 * player's scale (mirrored when D_0021DEB9 is set), turns it by the player's angle and sets flag 8. */
void func_004ACC90(void) {
    s32 ctx = func_00505B20();
    State *st = &D_00308C60;
    f32 pos[2];
    f32 angle;
    f32 sx;
    f32 sy;

    func_004AB800(pos, st->x, st->y);
    func_005052D0(0x70008, pos[0], pos[1]);
    angle = D_00308C80[ctx].angle;
    sy = st->height / D_00308C80[ctx].scale * 1.33333f;
    sx = st->width / D_00308C80[ctx].scale;
    if (D_0021DEB9 != 0) {
        sx = -sx;
        angle = -angle;
    }
    func_00506978(0x70008, sx, sy);
    func_00504B90(0x70008, angle);
    D_00308C80[ctx].flags |= 8;
}
