#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct HandoffChild HandoffChild;
typedef struct {
    u8 pad[0x140];
    void (*refresh)(HandoffChild *);
} HandoffMethods;

struct HandoffChild {
    u8 pad[0x58];
    HandoffMethods *methods;
};

typedef struct {
    u8 pad0[0x8];
    s32 state;
    u8 padC[0x4];
    s32 f10;
} MemcardState;

extern MemcardState memcard_state;
extern s32 frontend_return_screen;
s32 mp_profile_card_next_step = 0;

s32 memcard_screen_get_state_level(void);
void game_state_request(s32, s32, s32, s32, s32);

/* Picks the next step from the memory card state and writes it to `mp_profile_card_next_step` (1 or 3). When the
   card is ready it also requests game state 0x10 and calls the page's refresh method. */
void mp_profile_card_choose_next_step(HandoffChild *page) {
    MemcardState *card;
    s32 *menu_state;

    card = &memcard_state;
    if (card->state != 2) {
        mp_profile_card_next_step = 3;
    } else if (card->f10 != 0) {
        mp_profile_card_next_step = 1;
    } else if (memcard_screen_get_state_level() == 0x12) {
        mp_profile_card_next_step = 1;
    } else if (memcard_screen_get_state_level() != 1) {
        mp_profile_card_next_step = 3;
    } else {
        game_state_request(0x10, 1, 3, 0, 0);
        menu_state = &frontend_return_screen;
        *menu_state = 6;
        page->methods->refresh(page);
        mp_profile_card_next_step = 3;
    }
}
