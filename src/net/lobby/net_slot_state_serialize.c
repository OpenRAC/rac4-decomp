/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 field_mask; u16 f4; s32 slot_index; char operation[1]; } SlotStateRecord;
extern s32 dme_stream_copy_bytes(s32, s32, void *, s32);
extern s32 dme_stream_copy_byte(s32, s32, void *);
/* Serializes the slot-state record (a word, a half-word, a word and a byte). Returns 0 or -21. */
s32 net_slot_state_serialize(s32 mode, s32 stream, SlotStateRecord *record) {
    if (dme_stream_copy_bytes(mode, stream, &record->field_mask, 4) == 0) {
        return -0x15;
    }
    if (dme_stream_copy_bytes(mode, stream, &record->f4, 2) == 0) {
        return -0x15;
    }
    if (dme_stream_copy_bytes(mode, stream, &record->slot_index, 4) == 0) {
        return -0x15;
    }
    return dme_stream_copy_byte(mode, stream, record->operation) != 0 ? 0 : -0x15;
}
