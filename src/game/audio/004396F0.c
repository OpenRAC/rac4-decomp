/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/audio/00439CE8.c, with the US names. */
#include "common.h"
#include "names/game_data.h"

typedef struct Stream {
    s32 state : 8;
    s32 id : 4;
    s32 key : 16;
    s32 grp : 4;
} Stream;

typedef struct Ent {
    u8 pad0[0x1A];
    s16 idx;
    s32 id;
} Ent;

typedef struct Cls {
    u8 pad0[0xD];
    u8 count;
    u8 padE[0x1A];
    Ent *ents;
} Cls;

typedef struct Sound {
    u8 pad0[0x90];
    s32 banks[16];
} Sound;

typedef struct Keys {
    u8 pad0[4];
    s16 key[16];
} Keys;

extern u8 moby_class_slot[];
extern Cls *extra_class_data[];
extern Sound D_001D2200;
extern Keys D_0020B9C0;

/* Completion callback of a sound bank load: on success registers the bank and numbers the
   class's sound entries with it; on failure records the class as waiting and resets the stream
   state. */
void func_004396F0(s32 bank, s64 stream_ptr) {
    Stream *stream = (Stream *)(s32)stream_ptr;
    Cls *moby_class;
    s32 i;

    if (bank != 0) {
        moby_class = extra_class_data[moby_class_slot[stream->key]];
        for (i = 0; i < moby_class->count; i++) {
            moby_class->ents[i].id = stream->id;
            moby_class->ents[i].idx = i;
        }
        D_001D2200.banks[stream->id] = bank;
        stream->state = 5;
        return;
    }
    if (D_0020B9C0.key[stream->grp] == -1) {
        D_0020B9C0.key[stream->grp] = stream->key;
    }
    stream->state = 0;
}
