/* cflags: @divpad -ffast-math */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with a steering local and a func_00497AE0 prototype that disagrees with src/.
 * Matches only through a steering local (`panel = D_00221728;` before each func_005052D0 call; the global passed
 * directly gives SIZE 1000), and with func_00497AE0 declared int-last, which disagrees with src/game/00497AE0.c.
 * Reproduce: python3 tools/check_func.py --version pal func_004A6888 nonmatching/pal/game/func_004A6888.c --diff
 */
#include "common.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    u8 unknown18[8];
    f32 f20;
    f32 f24;
    u8 f28;
    u8 unknown29[3];
    f32 f2C;
    s8 f30[8];
    s32 f38;
    s32 f3C;
    u8 unknown40[0x10];
} State;

typedef struct {
    u8 unknown0[0x324];
    s32 *f324;
} Type2;

typedef struct {
    u8 unknown0[0x2EF4];
    Type2 *f2EF4;
} Type1;

extern State D_00308068[];
extern s32 D_00221728;
extern s32 D_00221730;
extern s32 D_0021EE54;
extern s8 D_0021F758[];
extern u32 D_003D1758[];
extern s32 func_00505B20(void);
extern void *func_00510BE8(s32 arg0);
extern f32 func_00475FF0(f32 value, f32 lower, f32 upper);
extern s32 func_005052D0(s32 handle, f32 a, f32 b);
extern s32 func_004A1A60(s32 *group, s32 index);
extern s32 func_00506590(s32 handle, u32 value);
extern void func_00497AE0(u32 first, u32 second, f32 value, f32 bias, u32 mode);
extern s32 func_0011D920(s8 *dst, s8 *format, ...);
extern u32 func_00499650(s32 row, s32 column);
extern u32 func_004989C0(s32 a0, s32 a1);
extern s32 func_00454480(s32 color, s32 target, f32 blend);
extern s32 func_005063C0(s32 handle, u32 value);

/* Fades this context's two panels, prints its counter and sizes its bars from the current values. */
void func_004A6888(void)
{
    s32 ctx;
    State *state;
    Type1 *player;
    s32 color;
    s32 panel;
    f32 a;
    f32 b;

    ctx = func_00505B20();
    state = &D_00308068[ctx];
    player = func_00510BE8(ctx);
    panel = D_00221728;
    func_005052D0(panel, 0.5f, func_00475FF0(state->f2C, 0.0f, 0.6f) * -0.14423077f + 0.5f);
    panel = D_00221730;
    func_005052D0(panel, 0.5f, (1.0f - func_00475FF0(state->f2C, 0.4f, 1.0f)) * -0.14423077f + 0.5f);
    if (state->f28) {
        func_00506590(func_004A1A60(&D_00221730, 9), D_003D1758[*player->f2EF4->f324]);
    }
    if (D_0021EE54 != 1) {
        func_00497AE0(func_004A1A60(&D_00221728, 9), func_004A1A60(&D_00221728, 10), state->f20, 0.0f, 0);
        func_0011D920(state->f30, D_0021F758, state->f14 >= 100.0f ? 3 : 2, (s32)state->fC, (s32)state->f14);
    }
    if (state->f28) {
        a = state->f0 / state->f8;
        b = state->f4 / state->f8;
        color = func_00454480(func_00499650(4, 1), 0x80FFFFFF, func_00475FF0((f32)state->f3C, 15.0f, 30.0f));
        func_005063C0(func_004A1A60(&D_00221730, 7), color);
        func_00497AE0(func_004A1A60(&D_00221730, 6), func_004A1A60(&D_00221730, 8), b < a ? b : a, 0.0f, 0);
        func_00497AE0(func_004A1A60(&D_00221730, 6), func_004A1A60(&D_00221730, 7), a < b ? b : a, 0.0f, 0);
    } else {
        a = state->fC / state->f14;
        b = state->f10 / state->f14;
        color = func_00454480(func_004989C0(ctx, 1), 0x80FFFFFF, func_00475FF0((f32)state->f38, 15.0f, 30.0f));
        func_005063C0(func_004A1A60(&D_00221728, 7), color);
        func_00497AE0(func_004A1A60(&D_00221728, 6), func_004A1A60(&D_00221728, 8), b < a ? b : a, 0.0f, 0);
        func_00497AE0(func_004A1A60(&D_00221728, 6), func_004A1A60(&D_00221728, 7), a < b ? b : a, 0.0f, 0);
    }
}
