#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s16 id;
    u8 pad02[0x22];
} StateSlot;

extern s32 spawn_wave_entry_is_spent(const void *state, s32 index);
extern s32 spawn_wave_entry_can_spawn(void *state, s32 index);
extern s32 text_id_remap(s32 classId);
extern s32 moby_pool_free_count(s32 classId);

/* Check for a live object associated with a pending, enabled slot. */
s32 spawn_wave_has_free_pool_slot(void *state)
{
    const StateSlot *slot = (const StateSlot *)((u8 *)state + 0x50);
    s32 index = 0;

    do {
        if (spawn_wave_entry_is_spent(state, index) != 0) {
            index++;
            goto advance_slot;
        }
        if (spawn_wave_entry_can_spawn(state, index) == 0) {
            index++;
            goto advance_slot;
        }
        if (slot->id == 0x253B) {
            if (moby_pool_free_count(0x99C) != 0)
                return 1;
            index++;
            goto advance_slot;
        }
        if (moby_pool_free_count(text_id_remap(slot->id)) != 0)
            return 1;
        index++;
advance_slot:
        slot++;
    } while (index < 8);
    return 0;
}
