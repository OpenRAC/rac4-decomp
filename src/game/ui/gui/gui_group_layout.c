#include "common.h"
#include "names/game.h"

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    s32 f10;
    s32 f14;
} GuiRect;

typedef struct {
    s32 f0[6];
    void (*arrange)(void *, void *, void *);
} GuiLayoutVtable;

typedef struct {
    s32 f0[6];
    void (*set_rect)(void *, void *);
} GuiElementVtable;

typedef struct {
    s32 f0;
    s32 f4;
    GuiLayoutVtable *vtable;
} GuiLayout;

typedef struct {
    s32 f0;
    s32 f4;
    GuiElementVtable *vtable;
    u32 flags;
} GuiElement;

typedef struct {
    u8 f0[0x40];
    GuiElement *children[0x69];
    GuiLayout *layout;
    s32 child_count;
    s32 f1EC;
    f32 left_fraction;
    f32 top_fraction;
    f32 right_fraction;
    f32 bottom_fraction;
} GuiGroup;

/* Computes a group's content rectangle inside the given rectangle and hands it to the custom
   layout object, or else passes the given rectangle to every visible child. Returns 1. */
s32 gui_group_layout(GuiGroup *group, GuiRect *rect) {
    GuiRect content;
    f32 width;
    f32 height;
    s32 i;

    width = rect->right - rect->left;
    height = rect->bottom - rect->top;
    content = *rect;
    content.left = width * group->left_fraction + rect->left;
    content.top = height * group->top_fraction + rect->top;
    content.right = width * group->right_fraction + rect->left;
    content.bottom = height * group->bottom_fraction + rect->top;

    if (group->layout != NULL) {
        group->layout->vtable->arrange(group->layout, &content, group->children);
    } else {
        for (i = 0; i < group->child_count; i++) {
            GuiElement *item = group->children[i];
            if (item->flags & 1) {
                if (!(item->flags & 0x10000)) {
                    item->vtable->set_rect(item, rect);
                }
            }
        }
    }

    return 1;
}
