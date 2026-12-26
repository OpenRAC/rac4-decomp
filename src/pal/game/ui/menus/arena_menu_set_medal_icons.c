#include "common.h"
#include "names/pal/game.h"

typedef struct State {
    u32 unknown;
    s32 group;
} State;

extern s32 ui_id_offset_pal(s32 *group, s32 id);
extern s32 gui_element_set_image_index(s32 handle, u32 resource);
extern s32 gui_element_set_visible(s32 handle, s32 visible);

/* Hides the five medal icons of a row, then, when enabled, shows as many as the count (1 to 5). */
void arena_menu_set_medal_icons(State *state, s32 enabled, s32 count)
{
    gui_element_set_image_index(ui_id_offset_pal(&state->group, 8), 0x7546);
    gui_element_set_image_index(ui_id_offset_pal(&state->group, 7), 0x7546);
    gui_element_set_image_index(ui_id_offset_pal(&state->group, 6), 0x7546);
    gui_element_set_image_index(ui_id_offset_pal(&state->group, 5), 0x7546);
    gui_element_set_image_index(ui_id_offset_pal(&state->group, 4), 0x7546);

    gui_element_set_visible(ui_id_offset_pal(&state->group, 8), 0);
    gui_element_set_visible(ui_id_offset_pal(&state->group, 7), 0);
    gui_element_set_visible(ui_id_offset_pal(&state->group, 6), 0);
    gui_element_set_visible(ui_id_offset_pal(&state->group, 5), 0);
    gui_element_set_visible(ui_id_offset_pal(&state->group, 4), 0);

    if (enabled) {
        switch (count) {
        case 5:
            gui_element_set_visible(ui_id_offset_pal(&state->group, 4), 1);
        case 4:
            gui_element_set_visible(ui_id_offset_pal(&state->group, 5), 1);
        case 3:
            gui_element_set_visible(ui_id_offset_pal(&state->group, 6), 1);
        case 2:
            gui_element_set_visible(ui_id_offset_pal(&state->group, 7), 1);
        case 1:
            gui_element_set_visible(ui_id_offset_pal(&state->group, 8), 1);
        }
    }
}
