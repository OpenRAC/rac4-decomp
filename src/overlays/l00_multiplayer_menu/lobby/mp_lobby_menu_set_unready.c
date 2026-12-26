#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 player_names[10][16];
    u8 clan_tags[10][8];
    u8 fF0[10];
    u8 fFA[10];
    u8 client_indices[10];
    u8 ready_states[10];
} MatchSetup;

extern MatchSetup *match_setup;
extern u8 local_is_host[];
extern u8 *mp_session;
extern void mp_lobby_menu_send_slot_request(u8 *obj, s32 a1, s32 a2);
extern s32 mp_lobby_slot_is_local(s32 arg0, s32 arg1, s32 *arg2);
extern void mp_room_slot_update(u8 *, s32, u8 *, s32, s32, s32, u8 *);

/* Clears the ready state of a local player's lobby slot: the host writes it directly and
   publishes the slot, a guest sends request 1 or 2 depending on the local player index. */
void mp_lobby_menu_set_unready(u8 *page, s32 slot) {
    s32 local_index;
    u8 *x;

    if (mp_lobby_slot_is_local((s32)page, slot, &local_index) != 0) {
        if (local_is_host[0] != 0) {
            x = *(u8 **)(mp_session + 0x48);
            match_setup->ready_states[slot] = 0;
            mp_room_slot_update(x, slot, match_setup->player_names[slot], match_setup->fF0[slot], match_setup->fFA[slot],
                              match_setup->ready_states[slot], match_setup->clan_tags[slot]);
        } else if (local_index == 0) {
            mp_lobby_menu_send_slot_request(page, 1, slot);
        } else {
            mp_lobby_menu_send_slot_request(page, 2, slot);
        }
    }
}
