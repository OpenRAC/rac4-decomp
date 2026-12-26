#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 hero_list[];

void *sound_from_handle(s16 arg0);
void sound_stop_handle(s32 arg0);
void hero_send_vehicle_exit_event(s32 arg0, s32 arg1, s32 arg2);

/* Stops the object's looping sound and, when a hero rides it, calls `hero_send_vehicle_exit_event` on that hero
   to let go. */
void vehicle_release_rider(void *moby)
{
    s32 pvars;
    s32 sound;
    s32 rider_index;
    s32 rider;

    rider = 0;
    pvars = *(s32 *)((u32)moby + 0xAC);
    sound = (s32)sound_from_handle(*(s16 *)(pvars + 0x2B8));
    if (sound != 0 && (s32)moby == *(s32 *)(sound + 0x1C) &&
        *(u8 *)(sound + 0x10) != 0) {
        sound_stop_handle(*(s32 *)(pvars + 0x2B8));
        *(s32 *)(pvars + 0x2B8) = -1;
    }
    rider_index = *(s32 *)(pvars + 0x2B4);
    if (rider_index >= 0) {
        rider = hero_list[rider_index];
    }
    if (rider != 0) {
        hero_send_vehicle_exit_event(rider, 0, 0);
    }
}
