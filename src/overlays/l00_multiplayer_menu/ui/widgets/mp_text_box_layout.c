/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/ui/widgets/mp_text_box_layout.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x5C];
    s32 parent;
    f32 x;
    f32 y;
    s32 child_count;
    s32 children[0];
} MenuGroup;

typedef union {
    s32 value;
    f32 raw;
} MenuPlacement;

extern s32 gui_element_get_size_level(s32 handle, f32 *width, f32 *height);
extern s32 gui_element_get_position_level(s32 handle, f32 *x, f32 *y);
extern s32 gui_text_box_get_layout_level(s32 handle, f32 *horizontal, f32 *vertical);
extern s32 gui_element_set_font_level(s32 handle, u32 mode);
extern void mp_text_box_wrap_lines(MenuGroup *group);

/* Records the parent element's size, shifts the x position when the first line element is left
   aligned, sets font 2 on every line element and rewraps the text. */
void mp_text_box_layout(MenuGroup *group)
{
    MenuPlacement horizontal;
    MenuPlacement vertical;
    f32 child_x, child_y;
    f32 child_width, child_height;
    f32 parent_x, parent_y;
    f32 parent_width, parent_height;

    s32 i;

    if (group->parent != 0) {
        gui_element_get_size_level(group->parent, &group->x, &group->y);
        if (group->children[0] != 0) {
            gui_text_box_get_layout_level(group->children[0], &horizontal.raw, &vertical.raw);
            if (horizontal.value == 1) {
                gui_element_get_position_level(group->children[0], &child_x, &child_y);
                gui_element_get_size_level(group->children[0], &child_width, &child_height);
                gui_element_get_position_level(group->parent, &parent_x, &parent_y);
                gui_element_get_size_level(group->parent, &parent_width, &parent_height);
                parent_x -= parent_width * 0.5f;
                group->x -= child_x - parent_x;
            }
        }

        for (i = 0; i < group->child_count; ++i) {
            gui_element_set_font_level(group->children[i], 2);
        }
    }

    mp_text_box_wrap_lines(group);
}
