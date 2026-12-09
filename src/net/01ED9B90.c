/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 {
    char pad0[0x18];
    s32 (*f18)(s32, s32, s32, s32 *, s32, s32, s32, void *);
    void *f1C;
} Type1;

typedef struct Type2 {
    char pad0[0x34];
    s32 f34;
    char pad38[8];
    s32 f40;
    s32 f44;
    s32 f48;
} Type2;

/* Stores three words in the request at +0x40 and hands it to the object's callback with the object's context pointer. */
s32 func_01ED9B90(Type1 *arg0, Type2 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    arg1->f44 = arg3;
    arg1->f48 = arg4;
    arg1->f40 = arg2;
    return arg0->f18(1, arg2, arg1->f34, &arg1->f40, 0, 0, 0, arg0->f1C);
}
