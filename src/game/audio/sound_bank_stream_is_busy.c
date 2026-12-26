#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u32 flags;
    s16 h[2];
    u8 pad[0x14 - 8 ];
} Hdr;

typedef struct {
    s32 a;
    s32 b;
    s32 id;
} StreamRecord;

typedef struct {
    s32 w;
    u8 pad[0xC];
} StreamSlot;

extern Hdr sound_bank_stream_state;
extern StreamSlot sound_bank_stream_slots[];
extern StreamRecord sound_bank_stream_records[];

/* Returns 0 when sound 'arg' is in the loaded table and no stream slot holds it in a state other
   than 0, 1 or 3; returns 1 otherwise, including when streaming is not ready. */
s32 sound_bank_stream_is_busy(s32 sound_id) {
    s32 i;
    s32 j;

    if (!(sound_bank_stream_state.flags & 1)) {
        return 1;
    }
    for (i = 0; i < 0x30; i++) {
        if (sound_id == sound_bank_stream_records[i].id) {
            break;
        }
    }
    if (i == 0x30) {
        return 1;
    }
    for (j = 0; j < 3; j++) {
        if (sound_id == ((sound_bank_stream_slots[j].w << 4) >> 16)) {
            s8 state = (s8)sound_bank_stream_slots[j].w;
            if (state != 3 && state != 1 && state != 0) {
                return 1;
            }
        }
    }
    return 0;
}
