#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 ui_list_update(void *);
extern void tip_menu_clear_dirty_bit1(void);
extern void tip_menu_show_picture(void);
extern void tip_menu_update_highlight(void);
extern void tip_menu_handle_input(void);
extern void gui_id_base_clear(s32 a0);
extern s32 gui_context_current(void);
extern unsigned int tip_seen_bits[];
extern u8 tip_menu_screens[];

/* Per-frame update of the current player's tip list: first clears the seen bit set only for a
   replayed tip, then runs the screen state and redraws what the dirty bits 1, 2 and 4 ask for. */
void tip_menu_update(s32 arg0) {
    s32 index = gui_context_current();
    s32 off = index * 0x280;
    s32 *screen = (s32 *)(tip_menu_screens + off);
    s32 *slot = (s32 *)(off + (tip_menu_screens + 0x27C));
    s32 id = *slot;

    if (id != -1) {
        if (id >= 0)
            tip_seen_bits[(unsigned int)id >> 5] &= ~(1u << (id & 31));
        *slot = -1;
    }
    switch (screen[0]) {
    case 1:
        screen[0] = 0;
        break;
    case 2:
        gui_id_base_clear(arg0);
        break;
    case 0:
        tip_menu_handle_input();
        break;
    }
    if (screen[2] & 1)
        tip_menu_clear_dirty_bit1();
    if (screen[2] & 2)
        tip_menu_show_picture();
    ui_list_update(screen + 0x210 / 4);
    if (screen[2] & 4)
        tip_menu_update_highlight();
}
