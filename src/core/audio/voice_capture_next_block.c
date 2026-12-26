#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 voice_capture_read_index = 0;
s32 voice_capture_write_index = 0;
extern s32 voice_capture_block_ring[];

// Advance the tracked table index and return the address of its entry
s32 voice_capture_next_block(void) {
    s32 cur = voice_capture_read_index;
    s32 addr = 0;
    s32 next;
    s32 val;

    if (cur != voice_capture_write_index) {
        next = cur + 1;
        addr = cur * 0x140 + (s32)voice_capture_block_ring;

        if (next >= 0) {
            val = ((next ^ 8) == 0) ? 0 : next;
        } else {
            val = 8;
        }

        voice_capture_read_index = val;
    }

    return addr;
}
