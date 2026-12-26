#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    union {
        s32 word;
        s8 state;
    } control;
    u8 rest[0xC];
} StreamSlot;

typedef struct {
    u32 flags;
    s16 pending[2];
    u8 pad8[0xC];
    StreamSlot slots[3];
} StreamState;

extern StreamState sound_bank_stream_state;
extern StreamSlot sound_bank_stream_slots[];
extern s32 sound_bank_stream_bank_handles[];
extern void sound_bank_stream_update(void);
extern void spin_wait(s32);
extern void sound_bank_slot_unload_callback(s32, s64);
extern void snd_queue_command_06(s32, s32, s32);

/* Poll pending state slots and dispatch the reset callbacks. */
void sound_bank_stream_unload_all(void)
{
    s32 i;
    s32 attempts;
    s32 pending;
    StreamSlot *pollbase;
    StreamState *state;

    if (!(sound_bank_stream_state.flags & 1))
        return;

    {
        s8 one = 1;
        for (i = 2; i >= 0; --i)
            if (sound_bank_stream_slots[2 - i].control.state)
                sound_bank_stream_slots[2 - i].control.state = one;
    }
    state = &sound_bank_stream_state;
    state->pending[0] = -1;
    pollbase = state->slots;
    state->pending[1] = -1;
    attempts = 120;
    do {
        StreamSlot *slot;
        pending = 0;
        sound_bank_stream_update();
        spin_wait(10000);
        for (i = 2, slot = pollbase; i >= 0; --i)
            pending = (slot++->control.state != 0) ? 1 : pending;
        if (!pending)
            break;
    } while (--attempts != -1);

    if (attempts == 0) {
        for (i = 0; i < 3; i++) {
            StreamSlot *slot = &sound_bank_stream_slots[i];
            if (slot->control.state) {
                s32 index = (s32)((u32)slot->control.word << 20) >> 28;
                snd_queue_command_06(sound_bank_stream_bank_handles[index], (s32)sound_bank_slot_unload_callback, (s32)slot);
            }
        }
        sound_bank_stream_update();
        spin_wait(10000);
        sound_bank_stream_update();
    }
}
