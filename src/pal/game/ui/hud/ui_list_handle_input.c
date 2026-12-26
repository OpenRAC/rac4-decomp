#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef void (*Action)(s32 cancelled);
typedef struct Entry {
    u8 enabled;
    u8 reserved[3];
    const char *label;
    Action action;
} Entry;
typedef struct State {
    u8 prefix[0x2C];
    s32 selected;
    u8 unknown30[0xC];
    Entry *entries;
    Action close;
} State;

extern u8 ui_lists[];
extern s32 ui_take_menu_button(s32 mode);
extern void ui_list_move_selection(s32 forward);

void ui_list_handle_input(s32 context)
{
    State *state = (State *)((u32)ui_lists + ((u32)context << 9));
    s32 forward = 0;
    Action action;

    switch (ui_take_menu_button(6)) {
    case 1:
        action = ((Entry *)((u32)state->entries + (u32)state->selected * 12u))->action;
        if (action) {
            action(0);
        }
        break;
    case 13:
        if (state->close) {
            state->close(1);
        }
        break;
    case 2:
        if (state->close) {
            state->close(0);
        }
        break;
    case 5:
        forward = 1;
    case 6:
        ui_list_move_selection(forward);
        break;
    }
}
