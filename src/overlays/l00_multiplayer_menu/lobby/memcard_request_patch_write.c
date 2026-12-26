#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct MemcardRecord {
    u8 pad0[0xC];
    s32 free_kb;
    u8 pad10[0x14];
    u32 requested_size;
    u8 pad28[0xAC];
} MemcardRecord;

typedef struct MemcardState {
    MemcardRecord records[2];
    u8 pad1A8[0x8];
    s32 selected_slot;
    u8 pad1B4[0x10];
    s32 f1C4;
    u8 pad1C8[0x4];
    s32 pending_request;
    s32 request_slot;
    u8 pad1D4[0x8];
    s32 f1DC;
} MemcardState;

extern MemcardState memcard_state;

/* Requests the write of arg1 bytes (at least 0x10000) from arg0 to the patch file of the selected card; returns
   whether the request (state 0x24) is set. */
s32 memcard_request_patch_write(s32 arg0, u32 arg1) {
    s32 cur = memcard_state.selected_slot;

    if (cur == -1 || (u32)((memcard_state.records[0].free_kb << 10) + 0x10000) < arg1) {
        return 0;
    }
    if (memcard_state.f1C4 < 3 && memcard_state.pending_request < 0) {
        memcard_state.f1DC = arg0;
        if (arg1 < 0x10000) {
            memcard_state.records[cur].requested_size = 0x10000;
        } else {
            memcard_state.records[cur].requested_size = arg1;
        }
        if (memcard_state.pending_request < 0) {
            memcard_state.pending_request = 0x24;
            memcard_state.request_slot = memcard_state.selected_slot;
        }
    }
    return memcard_state.pending_request == 0x24;
}
