/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss.
 * BYTES 8/160. Eight words differ. The saved float registers and locations of the saved return address and object are swapped.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0071DBC0 nonmatching/pal/l00_multiplayer_menu/func_L00_0071DBC0.c --diff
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

/* Forward the dialog arguments to the child at +0xF0, then report whether its byte at +0x277 is clear. */
s32 func_L00_0071DBC0(Obj *obj, void *a, void *b, s32 c, s32 d, s32 e, s32 f, s32 g, u8 h, u8 i, u8 j, u8 k, s32 fn, f32 x, f32 y) {
    Child *child;
    f32 first;
    f32 second;

    child = obj->fF0;
    first = x;
    second = y;
    if (child != 0) {
        func_L00_007690C8(child, a, b, c, d, e, f, g, h, i, j, k);
        func_L00_00769108(child, first, second);
        func_L00_0071D6E8(obj, 0x23, fn);
        return child->f277 == 0;
    }
    return 0;
}
