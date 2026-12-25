/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; u16 f10; char f12[1]; } Obj;
extern s32 func_01EAA130(s32, s32, void *, s32);
extern s32 func_01EAA218(s32, s32, void *);
/* Serializes the slot-open record (four words, a half-word and a byte). Returns 0 or -21. */
s32 func_01EDA4F8(s32 mode, s32 stream, Obj *record) {
    if (func_01EAA130(mode, stream, &record->f0, 4) == 0) {
        return -0x15;
    }
    if (func_01EAA130(mode, stream, &record->f8, 4) == 0) {
        return -0x15;
    }
    if (func_01EAA130(mode, stream, &record->f4, 4) == 0) {
        return -0x15;
    }
    if (func_01EAA130(mode, stream, &record->fC, 4) == 0) {
        return -0x15;
    }
    if (func_01EAA130(mode, stream, &record->f10, 2) == 0) {
        return -0x15;
    }
    return func_01EAA218(mode, stream, record->f12) != 0 ? 0 : -0x15;
}
