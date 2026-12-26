/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0xAB4 - 0x14];
    u8 fAB4[0xB30 - 0xAB4];
} Type1;

extern Type1 challenge_menus[];
extern s32 challenge_menu_widgets;
extern s32 gui_context_current(void);
extern void challenge_menu_handle_input(void);
extern s32 timer_tick_pal(s32 *);
extern void gui_id_base_clear_ntsc(s32 *a0);
extern s32 scene_fade_in_advance(f32);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern void challenge_menu_build_list(void);
extern s32 ui_list_update(void *);
extern void challenge_menu_refresh_details(void);
extern void func_004C5FC8(void);

static inline f32 unit_ratio(f32 x, f32 start, f32 length)
{
    f32 v = (x - start) / length;
    v = v > 1.0f ? 1.0f : v;
    v = v < 0.0f ? 0.0f : v;
    return v;
}

/* Per-frame update of the current player's entry in `challenge_menus` (stride 0xB30). State 0 moves to 1, state 1
   calls challenge_menu_handle_input, state 2 calls `timer_tick_pal` on the timer at +8: if it returns nonzero,
   `gui_id_base_clear_ntsc`(descriptor); otherwise `scene_fade_in_advance`(0.05f) and `gui_element_set_alpha` on `challenge_menu_widgets` with
   (timer - 10) / 20 clamped to [0, 1]. Then the flag bits at +0x10 select updates, and the list at +0xAB4 is run. */
void challenge_menu_update(s32 *descriptor)
{
    s32 idx = gui_context_current();
    Type1 *p = &challenge_menus[idx];

    switch (p->f0) {
    case 0:
        p->f0 = 1;
        break;
    case 1:
        challenge_menu_handle_input();
        break;
    case 2:
        if (timer_tick_pal(&p->f8)) {
            gui_id_base_clear_ntsc(descriptor);
        } else {
            scene_fade_in_advance(0.05f);
            gui_element_set_alpha(challenge_menu_widgets, unit_ratio(p->f8, 10.0f, 20.0f));
        }
        break;
    }
    if (challenge_menus[idx].f10 & 4)
        challenge_menu_build_list();
    ui_list_update(p->fAB4);
    if (challenge_menus[idx].f10 & 2)
        challenge_menu_refresh_details();
    if (challenge_menus[idx].f10 & 1)
        func_004C5FC8();
}
