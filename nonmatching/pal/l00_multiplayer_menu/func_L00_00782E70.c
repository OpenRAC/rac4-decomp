/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss.
 * BYTES 47/240. The packed register saves and reloads use a different order and save area.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00782E70 nonmatching/pal/l00_multiplayer_menu/func_L00_00782E70.c --diff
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

/* Draw the object twice, lowering the first y by half of f16. */
void func_L00_00782E70(Obj *obj, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3,
        s32 stack0, s32 stack1, f32 x, f32 y, f32 f14, f32 f15, f32 f16) {
    obj->ops->f44(obj, a1, a2, a3, 2, 0, 0, stack1, x, y - f16 * 0.5f, f15, f16, 0.0f);
    obj->ops->f10(obj, a1, t0, t2, t3, stack0, 0, stack1, x, y);
}
