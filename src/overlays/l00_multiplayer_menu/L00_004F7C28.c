/* cflags: @ee29 -O2 -G0 */
#include "common.h"

/* PAL donor: src/pal/overlays/l00_multiplayer_menu/L00_004F7EA0.c (c36a0004), wrapper at 004F8128. */
extern void (*D_00466840)(void *);
extern void func_L00_004F84C8(s32, s32, s32, const char *, s32);

void func_L00_004F7C28(void *object) {
    if (D_00466840 != NULL) {
        D_00466840(object);
    } else {
        func_L00_004F84C8(26, 0x7C, 14, NULL, 0);
    }
}
