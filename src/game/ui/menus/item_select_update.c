#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 item_select_screens_short[];
extern void item_select_show_details(void);
extern void item_select_handle_input(void);
extern void item_select_pulse_models(void);
extern s32 gui_id_base_clear(s32);
extern s32 gui_context_current(void);

// Dispatch on the state word of the current owner's entry (`item_select_screens_short`, 0x64 bytes
// each): state 1 resets it to 0, state 2 runs `gui_id_base_clear` with param and
// state 0 runs `item_select_handle_input`. Then run `item_select_show_details` when bit 0 of +8 is set,
// and `item_select_pulse_models`.
void item_select_update(s32 param) {
    s32 *state = (s32 *)(item_select_screens_short + gui_context_current() * 0x64);
    switch (state[0]) {
    case 1:
        state[0] = 0;
        break;
    case 2:
        gui_id_base_clear(param);
        break;
    case 0:
        item_select_handle_input();
        break;
    }
    if (state[2] & 1) item_select_show_details();
    item_select_pulse_models();
}
