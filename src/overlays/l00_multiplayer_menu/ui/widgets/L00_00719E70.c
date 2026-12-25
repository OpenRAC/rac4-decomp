/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/ui/widgets/L00_0071DCD8.c, with the US names. */
#include "common.h"

typedef struct Type2 {
    u8 pad0[632];
    u8 f274;
} Type2;

typedef struct Type1 {
    u8 pad0[252];
    Type2 *f0F8;
} Type1;

extern void func_L00_00719880(void *arg0, s32 arg1, s32 arg2);
extern void func_L00_00763480(void *arg0);
extern void func_L00_007634B0(void *arg0, s32 arg1);

/* Prepares the object at +0xFC, runs menu page 0x26 modally with the given poll, then, if the
   object's byte at +0x274 is clear, passes `arg1` to a second routine on it. */
void func_L00_00719E70(Type1 *menu, s32 arg1, s32 poll) {
    Type2 *popup;

    popup = menu->f0F8;
    if (popup != NULL) {
        func_L00_00763480(popup);
        func_L00_00719880(menu, 38, poll);
        if (popup->f274 == 0) {
            func_L00_007634B0(popup, arg1);
        }
    }
}
