#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    s32 state : 8;
    s32 device : 4;
    s32 number : 16;
    s32 user : 4;
    s32 f4;
    s32 f8;
    s32 fC;
} Slot;

typedef struct {
    u32 f0;
    s16 f4[8];
} SoundBankStreamState;

extern SoundBankStreamState sound_bank_stream_state;
extern s16 sound_stream_user_requests[8];
extern Slot sound_bank_stream_slots[3];

extern s32 snd_dispatch_callbacks(void);
extern void sound_bank_slot_update_unload(Slot *);
extern void sound_bank_slot_load_callback(s32, s64);
extern void snd_queue_command_4c(u32, s32, s32, s32, s32, s32, s32, void (*)(s32, s64), s64);

/* What stands in a user's place while nothing is wanted. */
static __inline__ s16 nobody_waits(void) {
    return -1;
}

/* Starts the request that a user waits for in a free slot and retires the slot that the user had before. */
static __inline__ void start_request(s32 user) {
    s16 number = sound_stream_user_requests[user];

    if (number != -1) {
        Slot *empty = 0;
        Slot *old = 0;
        Slot *slot;
        s32 i;

        for (i = 0; i < 3; i++) {
            slot = &sound_bank_stream_slots[i];
            if (empty == 0 && slot->state == 0) {
                empty = slot;
            } else if (old == 0 && user == slot->user) {
                if (slot->state == 5) {
                    old = slot;
                }
            }
        }
        if (empty != 0) {
            empty->number = sound_stream_user_requests[user];
            empty->user = user;
            snd_queue_command_4c(0xBFE87362, 0xC, empty->number, empty->device, 0, 0, 0, sound_bank_slot_load_callback, (s32)empty);
            empty->state = 4;
            sound_stream_user_requests[user] = nobody_waits();
        }
        if (old != 0) {
            if (empty != 0) {
                old->state = 1;
            } else {
                old->state = 2;
            }
            old->f4 = 0x1E;
        }
    }
}

/* Updates the three slots of the loader, starts what its two users wait for and updates the slots again. */
void sound_bank_stream_update(void) {
    s32 i, k;

    if (!(sound_bank_stream_state.f0 & 1)) {
        return;
    }
    snd_dispatch_callbacks();
    for (i = 0; i < 3; i++) {
        sound_bank_slot_update_unload(&sound_bank_stream_slots[i]);
    }
    for (k = 0; k < 2; k++) {
        start_request(k);
    }
    for (i = 0; i < 3; i++) {
        sound_bank_slot_update_unload(&sound_bank_stream_slots[i]);
    }
}
