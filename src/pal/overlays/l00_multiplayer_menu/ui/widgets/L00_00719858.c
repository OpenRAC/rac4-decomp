#include "common.h"
#include "names/pal/levels.h"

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
extern s32 func_L00_0069FB20(s32 handle, f32 *x, f32 *y);
extern s32 func_L00_006A0710(s32 handle, f32 *horizontal, f32 *vertical);
extern s32 gui_element_set_font_level(s32 handle, u32 mode);
extern void func_L00_0071A0E8(MenuGroup *group);

/* Records the parent element's size, shifts the x position when the first line element is left
   aligned, sets font 2 on every line element and rewraps the text. */
void func_L00_00719858(MenuGroup *group)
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
            func_L00_006A0710(group->children[0], &horizontal.raw, &vertical.raw);
            if (horizontal.value == 1) {
                func_L00_0069FB20(group->children[0], &child_x, &child_y);
                gui_element_get_size_level(group->children[0], &child_width, &child_height);
                func_L00_0069FB20(group->parent, &parent_x, &parent_y);
                gui_element_get_size_level(group->parent, &parent_width, &parent_height);
                parent_x -= parent_width * 0.5f;
                group->x -= child_x - parent_x;
            }
        }

        for (i = 0; i < group->child_count; ++i) {
            gui_element_set_font_level(group->children[i], 2);
        }
    }

    func_L00_0071A0E8(group);
}
