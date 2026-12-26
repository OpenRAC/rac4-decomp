#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct VoiceStream {
    s32 handle;
    u16 id;
    u8 kind;
    u8 flags;
    u8 state;
    u8 previous;
    u8 pad0A[6];
    u16 serial;
    u16 request_flags;
    u32 source;
    u32 userdata;
    s32 unknown1C;
    f32 gain;
    f32 envelope;
    f32 remaining;
    f32 rate;
    u8 pad30[0x20];
} VoiceStream;

extern VoiceStream voice_streams[];
extern void func_00489EF0(void *);
extern void voice_stream_reset(void *, VoiceStream *);
extern u32 voice_stream_assign_handle(s32, VoiceStream *);
s32 voice_stream_alloc(s32, VoiceStream **);

s32 voice_stream_free_count = 0;

/* Resets the three voice stream slots and marks them all free. */
void voice_streams_init(void *manager)
{
    VoiceStream *entry;
    VoiceStream *end;

    voice_stream_free_count = 3;
    entry = voice_streams;
    end = entry + 3;
    do {
        voice_stream_reset(manager, entry);
        entry->state = 0;
        entry++;
    } while ((s32)entry < (s32)end);
}

/* Takes a free voice stream slot, fills in the sound id, kind, source and flags for it and
   returns its handle, or 0xFFFFFFFF when none is free. */
/* Initialize and register an idle entry. */
u32 voice_stream_request(s32 manager, s32 sound_id, s32 kind, u32 source, s32 request_flags)
{
    u32 handle = 0xFFFFFFFF;
    VoiceStream *slot = NULL;

    if (voice_stream_alloc(manager, &slot) != 0) {
        voice_stream_reset((void *)manager, slot);
        slot->request_flags = request_flags;
        slot->kind = kind;
        slot->id = sound_id;
        slot->source = source;
        slot->state = 1;
        handle = voice_stream_assign_handle(manager, slot);
    }
    return handle;
}

/* Takes the first idle voice stream slot, resets its tail block and writes its address to `out`;
   returns 0 when all three are busy. */
s32 voice_stream_alloc(s32 manager, VoiceStream **out)
{
    s32 found = 0;
    s32 i;
    VoiceStream *slot;

    for (i = 0; i < 3; i++) {
        slot = voice_streams + i;
        if (slot->state == 0) {
            voice_stream_free_count--;
            *out = slot;
            func_00489EF0(slot->pad30);
            found = 1;
            break;
        }
    }
    if (!found) {
        /* The failure path still counts down over all three slots. */
        for (i = 2; i >= 0; i--) {
        }
    }
    return found;
}

/* Frees a voice stream slot and invalidates its serial number. */
void voice_stream_free(void *slot)
{
    VoiceStream *entry = slot;

    voice_stream_free_count++;
    entry->serial = 0xFFFF;
    entry->state = 0;
}
