/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/L00_00719858.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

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

extern s32 func_L00_0069C438(s32 handle, f32 *width, f32 *height);
extern s32 func_L00_0069C340(s32 handle, f32 *x, f32 *y);
extern s32 func_L00_0069CF30(s32 handle, f32 *horizontal, f32 *vertical);
extern s32 func_L00_0069D6C0(s32 handle, u32 mode);
extern void func_L00_007162A0(MenuGroup *group);

void func_L00_00715A10(MenuGroup *group)
{
    MenuPlacement horizontal;
    MenuPlacement vertical;
    f32 child_x, child_y;
    f32 child_width, child_height;
    f32 parent_x, parent_y;
    f32 parent_width, parent_height;

    s32 i;

    if (group->parent != 0) {
        func_L00_0069C438(group->parent, &group->x, &group->y);
        if (group->children[0] != 0) {
            func_L00_0069CF30(group->children[0], &horizontal.raw, &vertical.raw);
            if (horizontal.value == 1) {
                func_L00_0069C340(group->children[0], &child_x, &child_y);
                func_L00_0069C438(group->children[0], &child_width, &child_height);
                func_L00_0069C340(group->parent, &parent_x, &parent_y);
                func_L00_0069C438(group->parent, &parent_width, &parent_height);
                parent_x -= parent_width * 0.5f;
                group->x -= child_x - parent_x;
            }
        }

        for (i = 0; i < group->child_count; ++i) {
            func_L00_0069D6C0(group->children[i], 2);
        }
    }

    func_L00_007162A0(group);
}
