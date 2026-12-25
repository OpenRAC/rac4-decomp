/* cflags: */
/* C from the PAL source 0045E478.c) (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "pal/record_001F1480.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern Type001F1480 message_records[];

typedef struct Tbl {
    u8 pad0[0xC];
    u16 xC;
    u8 padE[2];
} Tbl;

typedef struct Q {
    s32 x0;
} Q;

extern s32 voice_stream_free_count;
extern u32 D_0021DA70;
extern s32 current_level;
extern Q D_002214D0;
extern s32 D_00221388;
extern Tbl *message_table;
s32 D_00221380 = 0;
extern s32 D_00221534;

extern s32 func_0048A230(Q *q, s32 a, void *buf);
extern s32 voice_stream_play(Q *q, s32 a, s32 b, s32 c, s32 d);
extern s32 message_index_find(s32 a);

/* Plays a message's voice right away, if none is playing, more than 60 ticks passed since the
   last one and it was never shown. Returns 1 when it started, and counts it in the record. */
s32 func_0045DC60(s16 id, s16 record) {
    u8 buf[4];
    Type001F1480 *entry;
    s32 sound;
    s32 handle;
    u32 now;

    if (voice_stream_free_count > 0) {
        if (func_0048A230(&D_002214D0, D_00221388, buf) != 0) {
            return 0;
        }
        if (D_00221534 - D_00221380 < 0x3D) {
            return 0;
        }
        entry = &message_records[record];
        if (entry->f0 != 0) {
            return 0;
        }
        sound = message_table[message_index_find(id)].xC & 0x7FFF;
        handle = voice_stream_play(&D_002214D0, sound, 2, 0, message_table[message_index_find(id)].xC >> 15);
        D_00221388 = handle;
        if (func_0048A230(&D_002214D0, handle, buf) != 0) {
            D_00221380 = D_00221534;
            if (record >= 0) {
                if (entry->f0 < 0xFFFF) {
                    entry->f0 = entry->f0 + 1;
                }
                now = D_0021DA70;
                if (entry->f4 < now) {
                    entry->f4 = now;
                }
                entry->f8 = entry->f8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
            }
            return 1;
        }
    }
    return 0;
}
