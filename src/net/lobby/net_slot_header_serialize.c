/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 status; s32 f4; s32 f8; s32 fC; s32 f10; char f14; char f15[1]; } SlotMessageHeader;
extern s32 dme_stream_copy_bytes(s32, s32, void *, s32);
extern s32 dme_stream_copy_byte(s32, s32, void *);
/* Serializes a record in the given direction: a word and, only when it is 0, four more words and
   two byte fields. Returns 0 or -21. */
s32 net_slot_header_serialize(s32 mode, s32 stream, SlotMessageHeader *record) {
    if (dme_stream_copy_bytes(mode, stream, &record->status, 4) == 0) {
        return -0x15;
    }
    if (record->status != 0) {
        return 0;
    }
    if (dme_stream_copy_bytes(mode, stream, &record->f4, 4) == 0) {
        return -0x15;
    }
    if (dme_stream_copy_bytes(mode, stream, &record->f8, 4) == 0) {
        return -0x15;
    }
    if (dme_stream_copy_bytes(mode, stream, &record->fC, 4) == 0) {
        return -0x15;
    }
    if (dme_stream_copy_bytes(mode, stream, &record->f10, 4) == 0) {
        return -0x15;
    }
    if (dme_stream_copy_byte(mode, stream, &record->f14) == 0) {
        return -0x15;
    }
    return dme_stream_copy_byte(mode, stream, record->f15) != 0 ? 0 : -0x15;
}
