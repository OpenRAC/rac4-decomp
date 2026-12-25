/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[0x28]; s32 f28; } Obj;
s32 func_01ED9310(Obj *);
/* Stores a non-null pointer at +0x28 of an open slot. Returns 0 or -21. */
s32 func_01ED9B40(s32 value, Obj *slot) {
    if (func_01ED9310(slot) == 0) {
        return -0x15;
    }
    if (value == 0) {
        return -0x15;
    }
    slot->f28 = value;
    return 0;
}
