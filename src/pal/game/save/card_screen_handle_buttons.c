#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Pad {
    u8 pad0[0x1A4];
    s32 buttons;
} Pad;

typedef struct Card {
    u8 pad0[0x8];
    s32 state;
    u8 padC[0x4];
    s32 result;
} Card;

extern Pad *first_player_pad;
extern Card memcard_state_pal;
extern u8 D_0021EE98;
extern u8 D_0021EE99;
extern u8 D_002214E0__pal;
s32 card_screen_step = 0;
extern s32 memcard_screen_get_state_pal(void);
extern void memcard_screen_set_reply(s32);
extern void memcard_request(s32, s32, s32, s32);
extern void memcard_request_clear(s32);
extern void game_state_request_previous(s32, s32);
extern void memcard_screen_set_state(s32);
extern void savegame_load_default(void);
extern void game_request_level_one(void);
extern s32 memcard_request_pending(s32);

// Handles the buttons while a memory-card message is shown: for each card
// state it starts the next card step, closes the message or moves on.
void card_screen_handle_buttons(void)
{
    s32 b;

    switch (memcard_screen_get_state_pal()) {
    case 3:
        if (first_player_pad->buttons & 0x40) {
            memcard_screen_set_reply(3);
            card_screen_step++;
        }
        break;
    case 8:
        b = first_player_pad->buttons;
        if (b & 0x20) {
            memcard_request(5, 0, 0, 0);
        } else if (b & 0x10) {
            if (D_0021EE99) {
                game_request_level_one();
            } else {
                memcard_screen_set_reply(2);
                memcard_request_clear(1);
                memcard_request_clear(3);
                if (!D_0021EE98) {
                    game_state_request_previous(6, 0);
                }
            }
        }
        break;
    case 15:
        b = first_player_pad->buttons;
        if (b & 0x20) {
            break;
        }
        if (!(b & 0x10)) {
            break;
        }
        if (D_0021EE99) {
            game_request_level_one();
        } else {
            memcard_request_clear(0);
            memcard_screen_set_reply(2);
            if (!D_0021EE98) {
                card_screen_step++;
            }
        }
        break;
    case 22:
        if (first_player_pad->buttons & 0x40) {
            memcard_request_clear(0);
            memcard_screen_set_reply(3);
            /* Both arms are the same, but retail still loads D_0021EE98 here
               (into a delay slot). The original arms probably differed only
               in code compiled out of this build. */
            if (D_0021EE98) {
                card_screen_step++;
            } else {
                card_screen_step++;
            }
        }
        break;
    case 19:
    case 20:
    case 24:
        if (memcard_state_pal.state != 2) {
            game_request_level_one();
        } else {
            s32 v = memcard_state_pal.result;

            if (v == 0) {
                memcard_screen_set_state(11);
            } else if (v == -1) {
                memcard_state_pal.result = 0;
                memcard_screen_set_state(11);
            } else if (v == -2) {
                memcard_screen_set_state(7);
            } else {
                memcard_screen_set_state(14);
            }
            card_screen_step++;
        }
        break;
    case 14:
        if (!D_002214E0__pal) {
            break;
        }
    case 4:
    case 5:
    case 7:
        if (first_player_pad->buttons & 0x40) {
            memcard_request_clear(0);
            card_screen_step++;
        }
        break;
    case 21:
        if (D_0021EE98 && !D_002214E0__pal) {
            if (first_player_pad->buttons & 0x40) {
                savegame_load_default();
                memcard_request_clear(0);
                game_request_level_one();
            }
        } else if (D_0021EE99) {
            if (first_player_pad->buttons & 0x40) {
                game_request_level_one();
            }
        } else if (first_player_pad->buttons & 0x40) {
            memcard_request_clear(0);
            card_screen_step++;
        }
        break;
    case 26:
    case 27:
        b = first_player_pad->buttons;
        if (b & 0x40) {
            savegame_load_default();
            memcard_screen_set_reply(3);
            game_request_level_one();
        } else if (b & 0x10) {
            memcard_screen_set_reply(3);
            card_screen_step++;
        }
        break;
    case 6:
        if (D_0021EE98 && !D_002214E0__pal) {
            if (first_player_pad->buttons & 0x40) {
                savegame_load_default();
                memcard_request_clear(0);
                game_request_level_one();
            }
            if (first_player_pad->buttons & 0x10) {
                memcard_request_clear(0);
                memcard_screen_set_reply(2);
                card_screen_step++;
            }
        } else if (D_0021EE98) {
            if (first_player_pad->buttons & 0x40) {
                memcard_request_clear(0);
                memcard_screen_set_reply(2);
                card_screen_step++;
            }
        } else if (D_0021EE99) {
            if (first_player_pad->buttons & 0x20) {
                game_request_level_one();
            }
        } else if (first_player_pad->buttons & 0x40) {
            memcard_request_clear(0);
            memcard_screen_set_reply(2);
            card_screen_step++;
        }
        break;
    case 1:
    case 11:
    case 18:
        if (!memcard_request_pending(1) && !memcard_request_pending(3)) {
            card_screen_step++;
        }
        break;
    case 30:
        break;
    }
}
