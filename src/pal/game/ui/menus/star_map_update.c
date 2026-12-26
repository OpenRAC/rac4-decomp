/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern char star_map_menus[];
extern s32 star_map_page_ntsc;
extern s32 gui_context_current(void);
extern void star_map_handle_input(void);
extern void star_map_queue_hints(void);
extern s32 timer_tick_pal(s32 *);
extern void gui_id_base_clear_ntsc(s32 *a0);
extern s32 scene_fade_in_advance(f32);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern void star_map_fill_list(void);
extern void star_map_show_details(void);
extern s32 ui_list_update(void *);
extern void star_map_update_selection_box(void);

static inline f32 unit_ratio(f32 x, f32 start, f32 length)
{
    f32 v = (x - start) / length;
    v = v > 1.0f ? 1.0f : v;
    v = v < 0.0f ? 0.0f : v;
    return v;
}

/* Per-frame update of the star map: runs input, the fade before closing and the redraws flagged
   in the record. */
void star_map_update(s32 *descriptor)
{
    char *p = star_map_menus + gui_context_current() * 600;

    switch (*(s32 *)p) {
    case 0:
        *(s32 *)p = 1;
        break;
    case 1:
        star_map_handle_input();
        star_map_queue_hints();
        break;
    case 2:
        if (timer_tick_pal((s32 *)(p + 0xC))) {
            gui_id_base_clear_ntsc(descriptor);
        } else {
            scene_fade_in_advance(0.1f);
            gui_element_set_alpha(star_map_page_ntsc, unit_ratio(*(s32 *)(p + 0xC), 20.0f, 10.0f));
        }
        break;
    }
    if (*(s32 *)(p + 4) & 2)
        star_map_fill_list();
    if (*(s32 *)(p + 4) & 4)
        star_map_show_details();
    ui_list_update(p + 0x1EC);
    if (*(s32 *)(p + 4) & 1)
        star_map_update_selection_box();
}
