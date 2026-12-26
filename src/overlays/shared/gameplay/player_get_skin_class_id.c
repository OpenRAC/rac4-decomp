#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 *hero_count_ptr;
extern u8 *match_setup;
extern s32 local_client_index[];
extern s32 mp_skin_class_ids[];

/* Looks up the value in `mp_skin_class_ids` for the player's byte at +0xF0 of the match data (probably a
   skin id). With two or more in `hero_count_ptr`, or a player on another team than `local_client_index`, returns
   that value plus 1 (index 20 and up) or plus 100. */
s32 player_get_skin_class_id(s32 player_index) {
    s32 alternate = 0;
    s32 choice;

    if (*hero_count_ptr >= 2 || (match_setup + player_index)[0x104] != local_client_index[0]) {
        alternate = 1;
    }
    choice = (match_setup + player_index)[0xF0];
    if (choice < 0) {
        choice = 0;
    }
    if (alternate) {
        if (choice >= 20) {
            return mp_skin_class_ids[choice] + 1;
        }
        return mp_skin_class_ids[choice] + 100;
    }
    return mp_skin_class_ids[choice];
}
