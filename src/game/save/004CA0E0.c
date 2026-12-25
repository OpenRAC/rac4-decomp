#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void joint_pool_update_poses(void);
extern void func_00499CE0(s32 arg0);
extern void func_0049B0D8(s32 arg0);
extern void func_0049C4B0(s32, s32, s32, s32);
extern void func_004CA888(void);
extern void func_004CB5F8(void);
extern void func_004D22E0(s32 arg0);
extern s32 func_004D2360(s32 arg0);

typedef struct {
    u8 pad0[0x100];
    s32 unk100;
} Type1;

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    s32 unk14;
} Type2;

extern s32 save_select_gui;
extern Type1 save_slot_widgets[];
extern Type2 save_dialog;

/* Tears the save select screen down: dismisses any popup, runs the GUI cleanup and frees the
   loaded slot pictures. */
void func_004CA0E0(void) {
    s32 i;

    func_004CA888();
    if (func_004D2360(0) != 0) {
        func_004D22E0(0);
    }
    func_0049C4B0(0, 0, save_select_gui, 0);
    func_004CB5F8();
    if (save_dialog.unk10 != 0) {
        func_00499CE0(save_dialog.unk10);
        save_dialog.unk10 = 0;
    }
    for (i = 0; i < 4; i++) {
        if (save_slot_widgets[i].unk100 != 0) {
            func_00499CE0(save_slot_widgets[i].unk100);
            save_slot_widgets[i].unk100 = 0;
        }
    }
    if (save_dialog.unk14 != 0) {
        func_00499CE0(save_dialog.unk14);
        save_dialog.unk14 = 0;
    }
    func_0049B0D8(0);
    joint_pool_update_poses();
}
