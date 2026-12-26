#include "pal/menu_handoff.h"
#include "pal/card_state_001719C8.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

s32 mp_profile_card_next_step = 0;

s32 memcard_screen_get_state_level(void);

/* On query 0xB, open menu page 6 and return 1; on 0x12 publish 1 and return 1; otherwise 0. */
s32 func_L00_0075A970(PalMenuHandoffChild *obj) {
    PalMenuHandoffMethods *methods;
    s32 *slot;

    if (memcard_screen_get_state_level() == 0xB) {
        game_state_request(0x10, 1, 4, 0, 0);
        slot = &frontend_return_screen_l00;
        *slot = 6;
        methods = obj->methods;
        methods->refresh(obj);
        return 1;
    }
    if (memcard_screen_get_state_level() == 0x12) {
        mp_profile_card_next_step = 1;
        return 1;
    }
    return 0;
}

/* Choose the posted menu code from the card words and the query, opening page 6 only for query 1. */
void mp_profile_card_choose_next_step(PalMenuHandoffChild *page) {
    PalCardState *card;
    s32 *slot;

    card = memcard_state_pal;
    if (card->f08 != 2) {
        mp_profile_card_next_step = 3;
    } else if (card->f10 != 0) {
        mp_profile_card_next_step = 1;
    } else if (memcard_screen_get_state_level() == 0x12) {
        mp_profile_card_next_step = 1;
    } else if (memcard_screen_get_state_level() != 1) {
        mp_profile_card_next_step = 3;
    } else {
        game_state_request(0x10, 1, 3, 0, 0);
        slot = &frontend_return_screen_l00;
        *slot = 6;
        page->methods->refresh(page);
        mp_profile_card_next_step = 3;
    }
}
