/* cflags: -mno-split-addresses */
#include "moby_lifecycle.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

void func_0046C7D0(void *arg0, s32 arg1);
void moby_group_remove(u8 arg0, void *arg1);
s32 func_0046D590(u8 arg0);
void moby_free_anim_layers(void *arg0);
void joint_pool_free(void *arg0);
void func_00470260(s32 arg0);
void func_00470410(void *arg0, s32 arg1);
extern s32 game_frame_count;
extern u32 moby_list_start[];
extern s32 D_00221418;
extern s32 D_0022141C[];

typedef struct MobyRetireView {
    u8 pad0[0x20];
    u8 unk20;
    u8 unk21;
    u8 pad22[0x2D - 0x22];
    u8 unk2D;
    u8 pad2E[0x5C - 0x2E];
    s32 unk5C;
    u8 pad60[0xA0 - 0x60];
    s32 unkA0;
    u8 padA4[0xAC - 0xA4];
    s32 unkAC;
} Obj;

/* Deletes a moby: bumps its generation count, marks the slot free, leaves its group, frees its
   private data and joint layers and removes it from the collision grid. */
void moby_delete(Obj *moby) {
    s32 pvars;

    moby->unk2D++;
    if ((u32)moby < moby_list_start[0]) {
        moby->unk20 = 0xFD;
    } else {
        moby->unk20 = 0xFE;
        if (func_0046D590(moby->unk21) != 0) {
            moby_group_remove(moby->unk21, moby);
        }
        pvars = moby->unkAC;
        if (pvars != 0 && pvars >= D_00221418 && pvars < D_00221418 + (D_0022141C[0] << 6)) {
            func_00470260(pvars);
            moby->unkAC = 0;
        }
        while (moby->unk5C != 0) {
            func_0046C7D0(moby, moby->unk5C);
        }
    }
    moby->unkA0 = game_frame_count + 2;
    func_00470410(moby, 0x80807F7F);
    joint_pool_free(moby);
    moby_free_anim_layers(moby);
}
