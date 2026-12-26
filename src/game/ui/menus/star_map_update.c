/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
extern s32 scene_fade_in_advance(f32);
extern s32 timer_tick(s32 *);
extern s32 ui_list_update(void *);
extern void star_map_handle_input(void);
extern void star_map_queue_hints(void);
extern void star_map_fill_list(void);
extern void star_map_show_details(void);
extern void star_map_update_selection_box(void);
extern void gui_id_base_clear(s32 *a0);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_context_current(void);
extern s32 star_map_page;
extern u8 star_map_menus[];

/* Per-frame update of the star map: runs input, the fade before closing and the redraws flagged
   in the record. */
void star_map_update(s32 *screen) {
    s32 *menu = (s32 *)(star_map_menus + gui_context_current() * 0x258);

    switch (menu[0]) {
    case 1:
        star_map_handle_input();
        star_map_queue_hints();
        break;
    case 0:
        menu[0] = 1;
        break;
    case 2:
        if (timer_tick(menu + 3) != 0) {
            gui_id_base_clear(screen);
        } else {
            f32 t;
            f32 ten;
            scene_fade_in_advance(0.1f);
            ten = 10.0f;
            t = (f32)menu[3] - 20.0f;
            t = t / ten;
            gui_element_set_alpha(star_map_page, MAX(MIN(t, 1.0f), 0.0f));
        }
        break;
    }
    if (menu[1] & 2) {
        star_map_fill_list();
    }
    if (menu[1] & 4) {
        star_map_show_details();
    }
    ui_list_update(menu + 0x7B);
    if (menu[1] & 1) {
        star_map_update_selection_box();
    }
}
