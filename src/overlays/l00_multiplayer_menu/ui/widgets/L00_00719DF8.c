#include "common.h"

typedef struct Type2 {
    u8 pad0[0x274];
    u8 f274;
} Type2;

typedef struct Type1 {
    u8 pad0[0xF8];
    Type2 *f0F8;
} Type1;

extern void func_L00_00719880(void *arg0, s32 arg1, s32 arg2);
extern void func_L00_007629E0(void *arg0);
extern void func_L00_00762A08(void *arg0, s32 arg1);

/* Prepares the object at +0xF8, runs menu page 0x25 modally with the given poll, then, if the
   object's byte at +0x274 is clear, passes `arg1` to a second routine on it. */
void func_L00_00719DF8(Type1 *menu, s32 arg1, s32 poll) {
    Type2 *popup;

    popup = menu->f0F8;
    if (popup != NULL) {
        func_L00_007629E0(popup);
        func_L00_00719880(menu, 0x25, poll);
        if (popup->f274 == 0) {
            func_L00_00762A08(popup, arg1);
        }
    }
}
