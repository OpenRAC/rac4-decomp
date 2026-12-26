/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/audio/sound_bank_slot_load_callback.c, with the US names. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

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
extern Sound sound_system;
extern Keys sound_bank_stream_state;

/* Completion callback of a sound bank load: on success registers the bank and numbers the
   class's sound entries with it; on failure records the class as waiting and resets the stream
   state. */
void sound_bank_slot_load_callback(s32 bank, s64 stream_ptr) {
    Stream *stream = (Stream *)(s32)stream_ptr;
    Cls *moby_class;
    s32 i;

    if (bank != 0) {
        moby_class = extra_class_data[moby_class_slot[stream->key]];
        for (i = 0; i < moby_class->count; i++) {
            moby_class->ents[i].id = stream->id;
            moby_class->ents[i].idx = i;
        }
        sound_system.banks[stream->id] = bank;
        stream->state = 5;
        return;
    }
    if (sound_bank_stream_state.key[stream->grp] == -1) {
        sound_bank_stream_state.key[stream->grp] = stream->key;
    }
    stream->state = 0;
}
