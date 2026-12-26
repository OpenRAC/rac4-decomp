#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Entry1A4 {
    char pad0[0x18C];
    s32 selected;
    char pad190[0x14];
} Entry1A4;

typedef struct CheatOption CheatOption;
struct CheatOption {
    char pad0[4];
    u8 locked;
    char pad5[0x13];
    void (*change)(CheatOption *, s32);
    char pad1C[0x5C];
};

extern Entry1A4 cheat_menu_screens[];
extern CheatOption cheat_menu_entries[];
extern s32 gui_context_current(void);
extern s32 ui_take_menu_button(s32);
extern void ui_play_sound(s32);
extern void ui_menu_back(s32);
extern void cheat_menu_move(s32);
extern void cheat_menu_exit(void);

/* Handles the buttons on the cheat menu: left, right and confirm call the selected option's
   handler unless it is locked, up and down move, cancel and action 13 close. */
void cheat_menu_handle_input(void) {
    s32 flag = 0;
    s32 id = gui_context_current();
    Entry1A4 *e = &cheat_menu_screens[id];
    CheatOption *t;

    switch (ui_take_menu_button(6)) {
    case 7:
        t = &cheat_menu_entries[e->selected];
        if (t->locked != 0) {
            goto busy;
        }
        cheat_menu_entries[e->selected].change(t, 1);
        ui_play_sound(0x10);
        break;
    case 1:
    case 8:
        t = &cheat_menu_entries[e->selected];
        if (t->locked != 0) {
            goto busy;
        }
        cheat_menu_entries[e->selected].change(t, 0);
        ui_play_sound(0x10);
        break;
    busy:
        ui_play_sound(4);
        break;
    case 2:
        ui_menu_back(id);
        break;
    case 5:
        flag = 1;
    case 6:
        cheat_menu_move(flag);
        break;
    case 13:
        cheat_menu_exit();
        break;
    }
}
