/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct SkinMenu {
    char _p0[0x13A0];
    s32 swap_down;
    u8 is_swapping;
    u8 f13A5;
    char _p13A6[2];
    f32 slide_step;
    s32 slide_steps;
    s32 slide_frame;
} SkinMenu;
typedef struct Moby {
    char _p0[0x10];
    vu0_q position;
    char _p20[3];
    u8 alpha;
} Moby;

extern SkinMenu D_00321B98;
extern s32 skin_menu_widgets;
extern const char *text_get(s32);
extern Moby *hud_moby_get_pal(s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_text_ntsc(s32, const char *);

static __inline__ vu0_q sub_y(vu0_q v, vu0_q y) {
    __asm__("vsubx.y %0, %0, %1x" : "+j"(v) : "j"(y));
    return v;
}

/* Moves the two character models one step of the swap between the players, up or down, sets the
   matching hint, swaps their alpha half way and ends the swap on the last step. */
void skin_menu_slide_models(void) {
    SkinMenu *state = &D_00321B98;
    Moby *first = hud_moby_get_pal(0);
    Moby *second = hud_moby_get_pal(1);

    if (first == 0 || second == 0) {
        return;
    }
    if (state->swap_down != 0) {
        first->position = sub_y(first->position, vu0_load_x(state->slide_step));
        second->position = sub_y(second->position, vu0_load_x(state->slide_step));
        gui_element_set_text_ntsc(ui_id_offset_pal(&skin_menu_widgets, 0x18), text_get(0x301B));
    } else {
        first->position = vu0_add_y(first->position, vu0_load_x(state->slide_step));
        second->position = vu0_add_y(second->position, vu0_load_x(state->slide_step));
        gui_element_set_text_ntsc(ui_id_offset_pal(&skin_menu_widgets, 0x18), text_get(0x301A));
    }
    if (state->slide_frame == state->slide_steps / 2) {
        if (state->swap_down != 0) {
            first->alpha = 0;
            second->alpha = 0x80;
        } else {
            first->alpha = 0x80;
            second->alpha = 0;
        }
    }
    state->slide_frame++;
    if (state->slide_frame == state->slide_steps) {
        state->slide_frame = 0;
        state->is_swapping = 0;
        state->f13A5 = 1;
    }
}
