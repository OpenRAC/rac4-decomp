#include "common.h"

// When there is an object at +0xEC, store arg1 at its +0x284 and call func_L00_00719880(arg0, 0x22).

typedef struct Type2 {
    char _p0[0x284];
    s32 f284;
} Type2;

typedef struct Type1 {
    char _p0[0xEC];
    Type2 * fEC;
} Type1;

extern void func_L00_00719880(Type1 *arg0, s32 arg1);

/* Stores `arg1` at +0x284 of the object at +0xEC and runs menu page 0x22 modally; does nothing
   without the object. */
void func_L00_00719D28(Type1 *menu, s32 arg1) {
    Type2 *popup = menu->fEC;

    if (popup != 0) {
        popup->f284 = arg1;
        func_L00_00719880(menu, 0x22);
    }
}
