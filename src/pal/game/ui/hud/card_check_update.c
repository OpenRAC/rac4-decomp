#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern void ui_message_box_close(s32);
s32 card_check_state = 1;

/* `card_check_set_active` is src/game/ui/hud/card_check_set_active.c's func_004A1D58 on PAL. */
extern void card_check_set_active(s32 active);

typedef struct GameInfo {
    u8 pad00[8];
    s32 mode;
    s32 value;
    s32 unknown10;
    s32 ready;
    s16 code;
    u8 pad1A[0x1AA];
    s32 connection;
    s32 unknown1C8;
    s32 error;
} GameInfo;
extern u8 memcard_state_pal[];
extern const char *message_text_get(s32 label);
extern void ui_message_box_open(s32 mode, const char *text, void (*callback)(s32),
                          s32 buttons, s32 f4, s32 f5, s32 f6, f32 timeout);
extern void ui_menu_switch_page(s32 context, s32 mask);
extern void gui_id_base_clear(s32 *group);

/* Runs the memory card check: prompts when no PS2 card is present or a card lacks free space,
   waits for the card to change, then closes the screen. */
void card_check_update(s32 *screen)
{
    switch (card_check_state) {
    case 1: {
        GameInfo *card = (GameInfo *)memcard_state_pal;
        if (card->connection == 2 && card->error < 0) {
            if (card->mode != 2) {
                ui_message_box_open(0, message_text_get(0x19C), card_check_set_active,
                              3, 0, 0, 0, -1.0f);
                card_check_state = 2;
            } else if (card->ready != 0 && card->code < -1 && card->value < 400) {
                ui_message_box_open(0, message_text_get(0x199), card_check_set_active,
                              3, 0, 0, 0, -1.0f);
                card_check_state = 3;
            } else {
                card_check_state = 4;
            }
        }
        break;
    }
    case 2: {
        GameInfo *card = (GameInfo *)memcard_state_pal;
        if (card->connection == 2 && card->error < 0 && card->mode == 2) {
            ui_message_box_close(0);
            card_check_state = 1;
        }
        break;
    }
    case 3: {
        GameInfo *card = (GameInfo *)memcard_state_pal;
        if (card->connection == 2 && card->error < 0 && card->mode != card->connection) {
            ui_message_box_close(0);
            ui_message_box_open(0, message_text_get(0x19C), card_check_set_active,
                          3, 0, 0, 0, -1.0f);
            card_check_state = 1;
        }
        break;
    }
    case 4:
        ui_menu_switch_page(0, 0x20);
        gui_id_base_clear(screen);
        break;
    }
}
