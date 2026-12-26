/* cflags: -mno-split-addresses */
#include "moby_lifecycle.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

void moby_remove_joint_modifier(void *arg0, s32 arg1);
void moby_group_remove(u8 arg0, void *arg1);
s32 func_0046D590(u8 arg0);
void moby_free_anim_layers(void *arg0);
void joint_pool_free(void *arg0);
void moby_vars_free(s32 arg0);
void moby_grid_update_cells(void *arg0, s32 arg1);
extern s32 game_frame_count;
extern u32 moby_list_start[];
extern s32 moby_vars_pool_base;
extern s32 moby_vars_pool_block_count[];

typedef struct MobyRetireView {
    u8 pad0[0x20];
    u8 state;
    u8 group_index;
    u8 pad22[0x2D - 0x22];
    u8 generation;
    u8 pad2E[0x5C - 0x2E];
    s32 joint_modifiers;
    u8 pad60[0xA0 - 0x60];
    s32 reuse_frame;
    u8 padA4[0xAC - 0xA4];
    s32 pvars;
} Obj;

/* Deletes a moby: bumps its generation count, marks the slot free, leaves its group, frees its
   private data and joint layers and removes it from the collision grid. */
void moby_delete(Obj *moby) {
    s32 pvars;

    moby->generation++;
    if ((u32)moby < moby_list_start[0]) {
        moby->state = 0xFD;
    } else {
        moby->state = 0xFE;
        if (func_0046D590(moby->group_index) != 0) {
            moby_group_remove(moby->group_index, moby);
        }
        pvars = moby->pvars;
        if (pvars != 0 && pvars >= moby_vars_pool_base && pvars < moby_vars_pool_base + (moby_vars_pool_block_count[0] << 6)) {
            moby_vars_free(pvars);
            moby->pvars = 0;
        }
        while (moby->joint_modifiers != 0) {
            moby_remove_joint_modifier(moby, moby->joint_modifiers);
        }
    }
    moby->reuse_frame = game_frame_count + 2;
    moby_grid_update_cells(moby, 0x80807F7F);
    joint_pool_free(moby);
    moby_free_anim_layers(moby);
}
