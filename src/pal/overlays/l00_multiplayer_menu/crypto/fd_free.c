/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0xC];
    s32 opened;
    s32 enabled;
    s32 f14;
    u8 pad18[4];
    s32 handle;
} PalRecordHandle;

extern s32 sceClose(s32);

/* Closes the descriptor if the stream owns it and was initialized, then clears the init and
   offset fields. Returns 0 for a null stream. */
s32 fd_free(PalRecordHandle *record)
{
    if (record == NULL) {
        return 0;
    }
    if (record->enabled != 0) {
        if (record->opened != 0) {
            sceClose(record->handle);
        }
        record->opened = 0;
        record->f14 = 0;
    }
    return 1;
}
