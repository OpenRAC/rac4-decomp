/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 field_mask; s32 slot_index; s32 f8; s32 fC; u16 f10; char event_mask[1]; } SlotOpenRecord;
extern s32 dme_stream_copy_bytes(s32, s32, void *, s32);
extern s32 dme_stream_copy_byte(s32, s32, void *);
/* Serializes the slot-open record (four words, a half-word and a byte). Returns 0 or -21. */
s32 net_slot_open_serialize(s32 mode, s32 stream, SlotOpenRecord *record) {
    if (dme_stream_copy_bytes(mode, stream, &record->field_mask, 4) == 0) {
        return -0x15;
    }
    if (dme_stream_copy_bytes(mode, stream, &record->f8, 4) == 0) {
        return -0x15;
    }
    if (dme_stream_copy_bytes(mode, stream, &record->slot_index, 4) == 0) {
        return -0x15;
    }
    if (dme_stream_copy_bytes(mode, stream, &record->fC, 4) == 0) {
        return -0x15;
    }
    if (dme_stream_copy_bytes(mode, stream, &record->f10, 2) == 0) {
        return -0x15;
    }
    return dme_stream_copy_byte(mode, stream, record->event_mask) != 0 ? 0 : -0x15;
}
