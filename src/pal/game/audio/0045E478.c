#include "common.h"
#include "pal/record_001F1480.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Tbl {
    u8 pad0[0xC];
    u16 xC;
    u8 padE[2];
} Tbl;

typedef struct Q {
    s32 x0;
} Q;

extern s32 voice_stream_free_count;
extern u32 D_0021DAF0;
extern s32 D_0021E298__pal;
extern Q D_00222648__pal;
extern s32 D_00222468__pal;
extern Tbl *D_00222464__pal;
s32 D_00222460__pal = 0;
extern s32 D_002226C4__pal;

extern s32 func_0048ACE8(Q *q, s32 a, void *buf);
extern s32 func_0048ABD8(Q *q, s32 a, s32 b, s32 c, s32 d);
extern s32 message_index_find(s32 a);

// Queues a request for entry b of the table at `message_records` when the queue at D_00222648__pal is free, then updates that entry's counters.
s32 func_0045E478(s16 id, s16 record) {
    u8 buf[4];
    Type001F1480 *entry;
    s32 sound;
    s32 handle;
    u32 now;

    if (voice_stream_free_count > 0) {
        if (func_0048ACE8(&D_00222648__pal, D_00222468__pal, buf) != 0) {
            return 0;
        }
        if (D_002226C4__pal - D_00222460__pal < 0x33) {
            return 0;
        }
        entry = &message_records[record];
        if (entry->f0 != 0) {
            return 0;
        }
        sound = D_00222464__pal[message_index_find(id)].xC & 0x7FFF;
        handle = func_0048ABD8(&D_00222648__pal, sound, 2, 0, D_00222464__pal[message_index_find(id)].xC >> 15);
        D_00222468__pal = handle;
        if (func_0048ACE8(&D_00222648__pal, handle, buf) != 0) {
            D_00222460__pal = D_002226C4__pal;
            if (record >= 0) {
                if (entry->f0 < 0xFFFF) {
                    entry->f0 = entry->f0 + 1;
                }
                now = D_0021DAF0;
                if (entry->f4 < now) {
                    entry->f4 = now;
                }
                entry->f8 = entry->f8 | (1 << ((D_0021E298__pal - 1) % 20)) | 0x80000000;
            }
            return 1;
        }
    }
    return 0;
}
