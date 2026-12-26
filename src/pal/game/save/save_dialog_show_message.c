#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef void (*Callback)(void);

typedef struct Screen {
    s32 mode;
    s32 selected;
    s32 flags;
} Screen;

extern Screen save_dialog;
s32 save_menu_mode = -1;
s32 save_dialog_answer_value = 1;
s32 D_0021FAD4 = 0;
extern u8 D_0021EE98;
extern s32 D_00171BAC[];
extern s32 save_data_work_buffer[];
extern void save_dialog_exit_answer(void);
extern void save_dialog_format_answer(void);
extern void save_dialog_create_answer(void);
extern void save_dialog_confirm_answer(void);
extern void save_dialog_slot_answer(void);
extern void save_dialog_new_game_answer(void);
extern void save_new_game_difficulty_chosen(void);
extern void save_difficulty_chosen(void);
extern void save_dialog_queue_save(void);
extern void save_dialog_fill_slot_summary(void);
extern void save_dialog_queue_load(void);
extern void save_select_start_loaded_game(void);
extern s32 save_dialog_box_is_open(void);
extern void save_dialog_close_box(void);
extern s32 difficulty_menu_is_open(s32);
extern void difficulty_menu_close(s32);
extern void difficulty_menu_open(s32, Callback, s32);
extern void save_dialog_open_box(char *, Callback, s32, s32);
extern char *message_text_get(s32);
extern char *text_get(s32);
extern void memcard_request(s32, s32, Callback, Callback);
extern void memcard_screen_set_reply(s32);
extern void save_pack_game_data(s32);
extern void savegame_unpack(s32);

// Moves the save screen to a new state. Most states show a message box
// (`save_dialog_open_box`) with its text and callback; some start another operation first.
void save_dialog_show_message(s32 state, s32 quiet)
{
    if (!quiet && save_dialog_box_is_open()) {
        save_dialog_close_box();
    }
    if (difficulty_menu_is_open(0)) {
        difficulty_menu_close(0);
    }
    switch (state) {
    case 0:
        if (save_menu_mode == 1) {
            if (D_0021EE98) {
                save_dialog_open_box(message_text_get(0x19C), save_dialog_new_game_answer, 3, 1);
            } else {
                save_dialog_open_box(message_text_get(0x19E), save_dialog_exit_answer, 2, 0);
            }
        } else {
            save_dialog_open_box(message_text_get(0x196), save_dialog_exit_answer, 2, 0);
        }
        break;
    case 1:
        save_dialog.flags |= 1;
        break;
    case 2:
        difficulty_menu_open(0, save_new_game_difficulty_chosen, save_dialog_answer_value);
        break;
    case 3:
        difficulty_menu_open(0, save_difficulty_chosen, save_dialog_answer_value);
        break;
    case 5:
        save_dialog_open_box(message_text_get(0x1A3), save_dialog_format_answer, 3, 1);
        break;
    case 6:
        memcard_request(5, 0, 0, 0);
        save_dialog_open_box(message_text_get(0x1AD), 0, 1, 0);
        break;
    case 7:
        memcard_screen_set_reply(3);
        save_dialog_open_box(message_text_get(0x1B0), save_dialog_exit_answer, 2, 0);
        break;
    case 8:
        memcard_request(6, 0, 0, 0);
        save_dialog_open_box(message_text_get(0x1AF), 0, 1, 0);
        break;
    case 9:
        save_dialog_open_box(message_text_get(0x1A0), save_dialog_create_answer, 3, 1);
        break;
    case 10:
        memcard_request(4, 0, 0, 0);
        save_dialog_open_box(message_text_get(0x1AE), 0, 1, 0);
        break;
    case 11:
        memcard_screen_set_reply(3);
        save_dialog_open_box(message_text_get(0x1B2), save_dialog_exit_answer, 2, 0);
        break;
    case 12:
        if (D_0021EE98) {
            save_dialog_open_box(message_text_get(0x3785), save_dialog_new_game_answer, 3, 1);
        } else {
            save_dialog_open_box(message_text_get(0x199), save_dialog_exit_answer, 2, 0);
        }
        break;
    case 13:
        save_dialog_open_box(message_text_get(0x30F2), save_dialog_confirm_answer, 3, 0);
        break;
    case 14:
        save_dialog_open_box(message_text_get(0x1A9), save_dialog_confirm_answer, 3, 1);
        break;
    case 15:
        D_0021FAD4 = D_00171BAC[0];
        memcard_request(2, save_dialog.selected, save_dialog_queue_save, save_dialog_fill_slot_summary);
        save_dialog_open_box(message_text_get(0x1AB), 0, 1, 0);
        break;
    case 17:
        memcard_screen_set_reply(3);
        if (D_0021FAD4) {
            save_dialog_open_box(message_text_get(0x1B3), save_dialog_confirm_answer, 2, 0);
        } else {
            save_dialog_open_box(message_text_get(0x1B2), save_dialog_confirm_answer, 2, 0);
        }
        break;
    case 18:
        save_dialog_open_box(message_text_get(0x1A2), save_dialog_new_game_answer, 3, 1);
        break;
    case 19:
        save_dialog_open_box(text_get(0x19A), save_dialog_new_game_answer, 3, 1);
        break;
    case 21:
        memcard_request(6, 0, 0, 0);
        save_dialog_open_box(message_text_get(0x1AF), 0, 1, 0);
        break;
    case 22:
        save_dialog_open_box(message_text_get(0x3788), save_dialog_exit_answer, 2, 0);
        break;
    case 23:
        save_dialog_open_box(message_text_get(0x144), save_dialog_slot_answer, 3, 1);
        break;
    case 24:
        save_pack_game_data(save_data_work_buffer[0]);
        memcard_request(3, save_dialog.selected, save_dialog_queue_load, save_select_start_loaded_game);
        save_dialog_open_box(message_text_get(0x1AC), 0, 1, 0);
        break;
    case 26:
        savegame_unpack(save_data_work_buffer[0]);
        memcard_screen_set_reply(3);
        save_dialog_open_box(message_text_get(0x1B1), save_dialog_confirm_answer, 2, 0);
        break;
    case 27:
        break;
    }
    save_dialog.mode = state;
}
