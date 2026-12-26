/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct ScreenState {
    s32 state;
    s32 flags;
    s32 timer;
    u8 unkC[0x4C8 - 0xC];
    u8 list[0x534 - 0x4C8];
} ScreenState;

extern ScreenState arena_menus[];
extern s32 arena_menu_page;
extern s32 gui_context_current(void);
extern void arena_menu_queue_hints(void);
extern void arena_menu_handle_input(void);
extern s32 timer_tick_pal(s32 *);
extern void gui_id_base_clear_ntsc(s32 *a0);
extern s32 scene_fade_in_advance(f32);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern void arena_menu_fill_list(void);
extern void arena_menu_show_details(void);
extern s32 ui_list_update(void *);
extern void arena_menu_redraw_list_frame(void);

static inline f32 unit_ratio(f32 x, f32 start, f32 length)
{
    f32 v = (x - start) / length;
    v = v > 1.0f ? 1.0f : v;
    v = v < 0.0f ? 0.0f : v;
    return v;
}

/* Per-frame update of the challenge screen: handles input, runs the fade-out before closing,
   redraws the parts flagged dirty and updates the list. */
void arena_menu_update(s32 *screen)
{
    ScreenState *menu = &arena_menus[gui_context_current()];

    switch (menu->state) {
    case 0:
        menu->state = 1;
        break;
    case 1:
        arena_menu_queue_hints();
        arena_menu_handle_input();
        break;
    case 2:
        if (timer_tick_pal(&menu->timer)) {
            gui_id_base_clear_ntsc(screen);
        } else {
            scene_fade_in_advance(0.05f);
            gui_element_set_alpha(arena_menu_page, unit_ratio(menu->timer, 10.0f, 20.0f));
        }
        break;
    }
    if (menu->flags & 2)
        arena_menu_fill_list();
    if (menu->flags & 1)
        arena_menu_show_details();
    ui_list_update(menu->list);
    if (menu->flags & 4)
        arena_menu_redraw_list_frame();
}
