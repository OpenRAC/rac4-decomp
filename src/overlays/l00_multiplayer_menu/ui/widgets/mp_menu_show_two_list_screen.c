/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x277];
    u8 f277;
} MpPanel;

typedef struct {
    u8 pad0[0xF0];
    MpPanel *panel;
} Menu;

extern void mp_two_list_screen_set_params(MpPanel *, s32 *, s32 *, s32, s32, s32, s32, s32, u8, u8, u8, u8);
extern void mp_two_list_screen_set_scale(MpPanel *, f32, f32);
extern void mp_menu_run_modal_page(Menu *, s32, s32 (*)(void));

s32 mp_menu_show_two_list_screen(Menu *menu, s32 *first, f32 x, s32 *second, f32 y, s32 start, s32 limit, s32 full, s32 step, s32 a, u8 b, u8 c, u8 d, u8 e, s32 (*done)(void)) STACK_ARGS;

/* Opens the menu's panel on two values at x, y, with done to be called at its end. Returns whether the panel's flag at 0x277 is
 * clear, or 0 when the menu has no panel. */
s32 mp_menu_show_two_list_screen(Menu *menu, s32 *first, f32 x, s32 *second, f32 y, s32 start, s32 limit, s32 full, s32 step, s32 a, u8 b, u8 c, u8 d, u8 e, s32 (*done)(void)) {
    MpPanel *panel = menu->panel;

    if (panel != 0) {
        mp_two_list_screen_set_params(panel, first, second, start, limit, full, step, a, b, c, d, e);
        mp_two_list_screen_set_scale(panel, x, y);
        mp_menu_run_modal_page(menu, 0x23, done);
        return panel->f277 == 0;
    }
    return 0;
}
