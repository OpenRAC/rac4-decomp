/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss.
 * BYTES 51/332. The packed register saves keep ra at the beginning of the frame instead of the end.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_007827B8 nonmatching/pal/l00_multiplayer_menu/func_L00_007827B8.c --diff
 */
typedef struct Obj Obj;
typedef struct Ops Ops;

typedef void (*WideFn)(Obj *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);
typedef void (*NarrowFn)(Obj *, s32, s32, s32, s32, s32, s32, s32, f32, f32);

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

/* Shift one coordinate by half a saved float and draw through two object callbacks. */
void func_L00_007827B8(Obj *obj, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3,
        s32 stack0, s32 stack1, s32 early, f32 x, f32 y, f32 f14, f32 f15, f32 f16) {
    f32 half;

    if (func_L00_007825A0(early) != 0) {
        return;
    }
    half = 0.5f;
    obj->ops->f44(obj, a1, a2, a3, 1, 1, 0, early, x, y - f16 * half, f15, f16, f14);
    obj->ops->f10(obj, a1, t0, t2, t3, stack0, 1, early, x + f15 * half, y);
}
