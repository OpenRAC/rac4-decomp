#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

s32 level_change_pending = 0;

/* Returns 1 when a level change has been requested. */
s32 level_change_is_pending(void) {
    return level_change_pending != 0;
}

extern s32 current_level;
extern s32 level_change_destination;
extern s32 requested_challenge_id;
extern s32 next_level;
extern u8 memcard_state[];
extern void level_asset_load_abort(void);
extern void func_0045CA58(s32 *);
extern void memcard_request_clear(s32);
extern void func_0045CB70(void);
extern void memcard_request_autosave(s32, s32);

u32 is_online_game = 0;

/* Records a request to change level: saves the current level, the destination and a parameter. A
   destination of -1 also clears some state; offline, it can also start the follow-up for the
   destination. */
void level_change_request(s32 destination, s32 prepare, s32 param)
{
    u8 *pointer;
    s32 state;
    s32 value;

    level_asset_load_abort();
    func_0045CA58(&destination);
    value = destination;
    state = current_level;
    level_change_pending = 1;
    level_change_destination = state;
    requested_challenge_id = param;
    next_level = value;
    if (value == -1) {
        pointer = memcard_state;
        if (*(s32 *)(pointer + 0x1E4) != 0) {
            *(s32 *)(pointer + 0x1E4) = 0;
        }
        if (*(s16 *)(pointer + 0x18) >= 0) {
            *(s16 *)(pointer + 0x18) = value;
        }
        memcard_request_clear(7);
    }
    if (is_online_game == 0 && prepare != 0) {
        func_0045CB70();
        memcard_request_autosave(0, next_level);
    }
}

/* The callback helpers share the mode and callback-count storage above. */

extern s32 snd_bank_index_by_id[];
extern s32 transition_sound_handles[];
extern s32 snd_bank_handles[];
extern void func_00159120(void);
extern void func_00159128(void);
extern void transition_sound_store_handle(s32, s32 *);
extern void snd_queue_command_11(s32, s32, s32, s32, s32, s32, void (*)(s32, s32 *), s32 *);
extern s32 snd_dispatch_callbacks(void);

s32 level_sound_slot_count = 0;

/* For a valid slot, resets the slot's word to -1 and queues sound command 11 for its handle,
   with a callback that writes into that word. */
void transition_sound_play(s32 slot_index)
{
    s32 index;
    s32 *slot;
    if (slot_index < 0 || slot_index >= level_sound_slot_count) {
        return;
    }
    index = snd_bank_index_by_id[slot_index];
    slot = &transition_sound_handles[index];
    *slot = -1;
    func_00159120();
    snd_queue_command_11(snd_bank_handles[index], 0, 0x400, 0, 0, 0, transition_sound_store_handle, slot);
    func_00159128();
    snd_dispatch_callbacks();
}


extern s32 snd_bank_handles[];
extern void func_00159120(void);
extern void func_00159128(void);
extern void snd_queue_command_06_no_callback(s32);
extern s32 snd_dispatch_callbacks(void);
extern void voice_headset_update(void);
extern void net_update(void);
extern void snd_queue_command_08(void);


/* Queues sound command 6 for every slot's handle, then waits until the sound queue is idle,
   running the voice headset and network updates while online. */
void transition_sounds_stop_all(void)
{
    u32 i;
    s32 one;
    func_00159120();
    for (i = 0; i < level_sound_slot_count; i++) {
        snd_queue_command_06_no_callback(snd_bank_handles[i]);
    }
    func_00159128();
    one = 1;
    while (snd_dispatch_callbacks() != 0) {
        if (is_online_game == one) {
            voice_headset_update();
            net_update();
        }
    }
    snd_queue_command_08();
}
