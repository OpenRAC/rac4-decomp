#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x8];
    s32 f8;
    char _pC[0x1D8];
    s32 f1E4;
};

s32 func_0015DB88(void *);
s32 gui_object_release(s32);
s32 gui_group_release_children();
extern s32 D_003D3508_[];
extern s32 D_003D3610_[];
#define D_003D3508 (D_003D3508_[0])
#define D_003D3610 (D_003D3610_[0])

/* Destroys a group: releases its children and custom layout object, then destroys the base
   element; frees the memory when bit 0 of the flags is set. */
void gui_group_destroy(Type1 *group, s32 destroy_flags) {
    s32 temp_a0;

    group->f8 = &D_003D3610;
    gui_group_release_children();
    temp_a0 = group->f1E4;
    if (temp_a0 != 0) {
        gui_object_release(temp_a0);
    }
    group->f1E4 = 0;
    group->f8 = &ui_widget_vtable;
    if (destroy_flags & 1) {
        func_0015DB88(group);
    }
}
