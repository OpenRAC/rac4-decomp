/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 4/160 (4 words differ).
 * First differing words at +0x18, +0x20, +0x84, +0x8C.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0071DBC0 nonmatching/pal/l00_multiplayer_menu/func_L00_0071DBC0.c --diff
 */
#include "common.h"

typedef struct Child {
    char pad0[0x277];
    u8 f277;
} Child;

typedef struct Obj {
    char pad0[0xF0];
    Child *fF0;
} Obj;

extern void func_L00_007690C8(Child *child, void *a, void *b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j, s32 k);
extern void func_L00_00769108(Child *child, f32 x, f32 y);
extern void func_L00_0071D6E8(Obj *obj, s32 code, s32 arg);

s32 func_L00_0071DBC0(Obj *obj, f32 x, f32 y, void *a, void *b, s32 c, s32 d, s32 e, s32 f, s32 g, u8 h, u8 i, u8 j, u8 k, s32 fn) {
    Child *child;
    child = obj->fF0;
    if (child != 0) {
        func_L00_007690C8(child, a, b, c, d, e, f, g, h, i, j, k);
        func_L00_00769108(child, x, y);
        func_L00_0071D6E8(obj, 0x23, fn);
        return child->f277 == 0;
    }
    return 0;
}
