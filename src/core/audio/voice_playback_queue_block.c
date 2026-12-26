#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { u8 b[8]; } Rec8;

extern Rec8 voice_decode_block_buffers_short[];
extern Rec8 voice_playback_second_slot_blocks[];
extern Rec8 voice_playback_third_slot_blocks[];
extern u8 voice_playback_queued_blocks_short[];

/* Appends the 8-byte record at arg1 to table arg0 (0, 1 or 2) and counts it in `voice_playback_queued_blocks_short`. */
s32 voice_playback_queue_block(s32 arg0, Rec8 *arg1) {
    switch (arg0) {
    case 0:
        voice_decode_block_buffers_short[voice_playback_queued_blocks_short[0]] = *arg1;
        voice_playback_queued_blocks_short[0] += 1;
        return 8;
    case 1:
        voice_playback_second_slot_blocks[voice_playback_queued_blocks_short[1]] = *arg1;
        voice_playback_queued_blocks_short[1] += 1;
        return 8;
    case 2:
        voice_playback_third_slot_blocks[voice_playback_queued_blocks_short[2]] = *arg1;
        voice_playback_queued_blocks_short[2] += 1;
        return 8;
    }
    return 0;
}
