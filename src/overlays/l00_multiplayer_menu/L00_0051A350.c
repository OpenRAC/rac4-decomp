/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004DE550). */
extern s32 func_L00_0051A258(void *);
extern void func_L00_004FAD28(void *);
extern void *func_L00_004FACD8(s32);

void *func_L00_0051A350(void) {
    void *p = func_L00_004FACD8(0x90);
    s32 *obj = p;
    if (obj != 0) {
        obj[0] = 0; obj[0x78 / 4] = 0; obj[0x74 / 4] = 0; obj[0x7C / 4] = 0; obj[0x80 / 4] = 0; *(s64 *)&obj[0x88 / 4] = 0;
        if (func_L00_0051A258(obj) != 0) return obj;
    }
    if (p != 0) func_L00_004FAD28(p);
    func_L00_004F84C8(6, 0x6D, 0x21, 0, 0);
    return 0;
}
