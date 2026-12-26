#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 sound_bank_stream_state[];

/* When streaming is ready, stores a value in the pending halfword for stream 'index'. */
void sound_bank_stream_set_pending(u32 value, s32 index)
{
    if (*(u32 *)sound_bank_stream_state & 1)
        *(u16 *)((u32)sound_bank_stream_state + ((u32)index << 1) + 4) = value;
}
