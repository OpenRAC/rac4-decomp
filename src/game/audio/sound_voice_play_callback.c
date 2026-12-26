#include "common.h"
#include "names/game.h"

typedef struct {
    void *owner;
    u8 pad04[0xC];
    u8 state;
    u8 pad11[0xB];
    s32 first;
    u8 pad20[0x20];
    s32 second;
} Entry;

/* Gives the entry of the handle a new owner (state 1 becomes 2); without an owner the entry is cleared. */
void sound_voice_play_callback(void *owner, s64 handle)
{
    Entry *entry = (Entry *)(s32)handle;

    if (!entry) {
        return;
    }
    entry->owner = owner;
    if (owner) {
        if (entry->state == 1) {
            entry->state = 2;
        }
    } else {
        entry->first = 0;
        entry->second = 0;
        entry->state = 0;
    }
}
