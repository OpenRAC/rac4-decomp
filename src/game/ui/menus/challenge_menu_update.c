/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
typedef struct {
    s32 state;
    s32 f4;
    s32 fade_frames;
    s32 fC;
    s32 flags;
    u8 pad[0xB30 - 0x14];
} ChallengeMenu;
extern s32 scene_fade_in_advance(f32);
extern s32 timer_tick(s32 *);
extern s32 ui_list_update(void *);
extern void challenge_menu_redraw_list_frame(void);
extern void challenge_menu_build_list(void);
extern void challenge_menu_refresh_details(void);
extern void challenge_menu_handle_input(void);
extern void gui_id_base_clear(s32 *a0);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_context_current(void);
extern s32 challenge_menu_widgets;
extern ChallengeMenu challenge_menus[];

/* Per-slot update: advances the state at +0, then runs the handlers selected by the flag bits at +0x10. */
void challenge_menu_update(s32 *descriptor) {
    s32 context = gui_context_current();
    ChallengeMenu *menu = &challenge_menus[context];

    switch (menu->state) {
    case 1:
        challenge_menu_handle_input();
        break;
    case 0:
        menu->state = 1;
        break;
    case 2:
        if (timer_tick(&menu->fade_frames) != 0) {
            gui_id_base_clear(descriptor);
        } else {
            f32 t;
            f32 ten;
            scene_fade_in_advance(0.05f);
            ten = 20.0f;
            t = (f32)menu->fade_frames - 10.0f;
            t = t / ten;
            gui_element_set_alpha(challenge_menu_widgets, MAX(MIN(t, 1.0f), 0.0f));
        }
        break;
    }
    if (challenge_menus[context].flags & 4) {
        challenge_menu_build_list();
    }
    ui_list_update((u8 *)menu + 0xAB4);
    if (challenge_menus[context].flags & 2) {
        challenge_menu_refresh_details();
    }
    if (challenge_menus[context].flags & 1) {
        challenge_menu_redraw_list_frame();
    }
}
