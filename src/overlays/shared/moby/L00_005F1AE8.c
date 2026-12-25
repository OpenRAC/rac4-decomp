/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct { s32 pad[11]; s32 f2C; } Sub;
typedef struct { u8 pad[0x34]; u16 flags; u8 pad2[0x76]; Sub *sub; } Obj;

/* Returns the word at +0x2C of the record at moby+0xAC when the mode bit 0x20 is set; 0
   otherwise. */
s32 func_L00_005F1AE8(Obj *moby) {
    if (moby == 0 || moby->sub == 0) {
        return 0;
    }
    if (moby->flags & 0x20) {
        return moby->sub->f2C;
    }
    return 0;
}
