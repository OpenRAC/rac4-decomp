#include "common.h"
#include "names/game.h"

typedef struct {
    s32 voice;
    u8 pad4[0x24];
    s16 sound;
    u8 pad2A[0x50 - 0x2A];
} Slot;

typedef struct {
    u8 pad0[0x22F0];
    Slot slots[4];
    u8 pad2430[0x266D - 0x2430];
    u8 flag;
    u8 pad266E[0x26E4 - 0x266E];
    s32 owner;
    u8 pad26E8[0x2F00 - 0x26E8];
    s32 channel;
    u8 pad2F04[0x2F10 - 0x2F04];
    u8 volume;
} Source;

extern void weapon_event_queue_push(s32, u8, s32, s32, s32, u8, s16, u8, s32, void *);

/* Plays a sound for one slot of the source, using the slot's own sound when the id is -1. */
void hero_queue_slot_sound_event(Source *src, u8 kind, s32 arg2, s16 id, u8 slot, void *data)
{
    s32 on = src->flag != 0;
    u8 volume = src->volume;

    if (id == -1) {
        id = src->slots[slot].sound;
    }
    weapon_event_queue_push(src->owner, kind, src->channel, on, arg2, volume, id, slot, src->slots[slot].voice, data);
}
