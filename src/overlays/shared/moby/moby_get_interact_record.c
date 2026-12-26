/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct { s32 pad[11]; s32 interact_record; } InteractVars;
typedef struct { u8 pad[0x34]; u16 flags; u8 pad2[0x76]; InteractVars *sub; } Obj;

/* Returns the word at +0x2C of the record at moby+0xAC when the mode bit 0x20 is set; 0
   otherwise. */
s32 moby_get_interact_record(Obj *moby) {
    if (moby == 0 || moby->sub == 0) {
        return 0;
    }
    if (moby->flags & 0x20) {
        return moby->sub->interact_record;
    }
    return 0;
}
