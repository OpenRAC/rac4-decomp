#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 voice_streams_short[];

/* Returns the record at index arg0 & 0xFFFF when its key (high halfword) matches and its flag byte at +8 is set, else NULL. */
void *voice_stream_from_handle(u32 arg0) {
    u8 *rec = voice_streams_short + (arg0 & 0xFFFF) * 0x50;
    void *res = 0;
    if ((arg0 >> 16) == *(u16 *)(rec + 0x10)) {
        if (rec[8] != 0) {
            res = rec;
        }
    }
    return res;
}
