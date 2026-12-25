/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; char f14; char f15[1]; } Obj;
extern s32 func_01EAA130(s32, s32, void *, s32);
extern s32 func_01EAA218(s32, s32, void *);
/* Serializes a record in the given direction: a word and, only when it is 0, four more words and
   two byte fields. Returns 0 or -21. */
s32 func_01EDA408(s32 mode, s32 stream, Obj *record) {
    if (func_01EAA130(mode, stream, &record->f0, 4) == 0) {
        return -0x15;
    }
    if (record->f0 != 0) {
        return 0;
    }
    if (func_01EAA130(mode, stream, &record->f4, 4) == 0) {
        return -0x15;
    }
    if (func_01EAA130(mode, stream, &record->f8, 4) == 0) {
        return -0x15;
    }
    if (func_01EAA130(mode, stream, &record->fC, 4) == 0) {
        return -0x15;
    }
    if (func_01EAA130(mode, stream, &record->f10, 4) == 0) {
        return -0x15;
    }
    if (func_01EAA218(mode, stream, &record->f14) == 0) {
        return -0x15;
    }
    return func_01EAA218(mode, stream, record->f15) != 0 ? 0 : -0x15;
}
