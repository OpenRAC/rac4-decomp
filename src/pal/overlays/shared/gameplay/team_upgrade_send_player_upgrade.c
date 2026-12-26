#include "pal/l41_tower_slots.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

extern s32 moby_guber_event_new(s32, s32, s32, s32);
extern void guber_event_write(u8 *, s32, s32);

/* Sends a type 3 event with a player index and two bytes, stores the value for that player in
   the table picked by the kind (1, 2 or 3) and clears the player's word. */
void team_upgrade_send_player_upgrade(s32 recipient, s32 slot, s32 group, s32 value)
{
    u8 *handle;
    struct {
        u8 byte;
        u8 pad[15];
        s32 word;
    } out;

    handle = (u8 *)moby_guber_event_new(recipient, 3, 0, 0xFA);
    if (handle != NULL) {
        out.word = slot;
        guber_event_write(handle, (s32)&out.word, 4);
        out.byte = (u8)group;
        guber_event_write(handle, (s32)&out.byte, 1);
        out.byte = (u8)value;
        guber_event_write(handle, (s32)&out.byte, 1);
    }

    if (group == 1) {
        match_player_stats.group1[slot] = (u8)value;
    } else if (group == 2) {
        match_player_stats.group2[slot] = (u8)value;
    } else if (group == 3) {
        match_player_stats.group3[slot] = (u8)value;
    }
    match_player_stats.slotWords[slot] = 0;
}
