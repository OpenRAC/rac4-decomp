/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    u8 pad00[0xC];
    s32 opened;
    s32 enabled;
    s32 f14;
    u8 pad18[4];
    s32 handle;
} PalRecordHandle;

extern s32 func_0012B5C8(s32);

s32 func_L00_0053C820(PalRecordHandle *record)
{
    if (record == NULL) {
        return 0;
    }
    if (record->enabled != 0) {
        if (record->opened != 0) {
            func_0012B5C8(record->handle);
        }
        record->opened = 0;
        record->f14 = 0;
    }
    return 1;
}
