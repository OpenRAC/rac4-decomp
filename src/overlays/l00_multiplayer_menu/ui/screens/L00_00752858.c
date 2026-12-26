#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef void (*Fn)(u8 *);
extern s32 memcard_card_type[];
extern s32 frontend_return_screen;
extern void gui_manager_set_page_skip_draw_frames(s32);
extern s32 game_state_request(s32, s32, s32, s32, s32);
s32 D_gp_a = 0;

/* If the card type is 2, requests game state 0x10 with option 3, sets `frontend_return_screen` to 7 and calls
   the screen's method at vtable +0x140; always sets the word after it to 2. */
void func_L00_00752858(u8 *screen) {
    if (memcard_card_type[0] == 2) {
        gui_manager_set_page_skip_draw_frames(10);
        game_state_request(0x10, 1, 3, 0, 0);
        frontend_return_screen = 7;
        (*(Fn *)(*(u8 **)(screen + 0x58) + 0x140))(screen);
    }
    D_gp_a = 2;
}
