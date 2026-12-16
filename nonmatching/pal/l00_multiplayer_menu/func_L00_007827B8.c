/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 17/332 (17 words differ).
 * First differing words at +0x4, +0x8, +0x14, +0x18.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_007827B8 nonmatching/pal/l00_multiplayer_menu/func_L00_007827B8.c --diff
 */
#include "common.h"

typedef struct Obj Obj;
typedef struct Ops Ops;

typedef void (*WideFn)(Obj *, s32, f32, f32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
typedef void (*NarrowFn)(Obj *, s32, f32, f32, s32, s32, s32, s32, s32, s32);

struct Ops {
    u8 pad0[0x10];
    NarrowFn f10;
    u8 pad14[0x30];
    WideFn f44;
};

struct Obj {
    Ops *ops;
};

extern s32 func_L00_007825A0(s32);

void func_L00_007827B8(Obj *obj, s32 a1, f32 x, f32 y, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 stack0, s32 stack1, s32 early, f32 f14, f32 f15, f32 f16) {
    f32 half;

    if (func_L00_007825A0(early) != 0) {
        return;
    }
    half = 0.5f;
    obj->ops->f44(obj, a1, x, y - f16 * half, a2, a3, 1, 1, 0, early, f15, f16, f14);
    obj->ops->f10(obj, a1, x + f15 * half, y, t0, t2, t3, stack0, 1, early);
}
