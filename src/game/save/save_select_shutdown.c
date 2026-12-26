#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void joint_pool_update_poses(void);
extern void asset_cache_release_handle(s32 arg0);
extern void ui_menu_enter_pending_page(s32 arg0);
extern void ui_box_detach(s32, s32, s32, s32);
extern void save_dialog_dismiss_popup(void);
extern void save_select_release(void);
extern void difficulty_menu_close(s32 arg0);
extern s32 difficulty_menu_is_open(s32 arg0);

typedef struct {
    u8 pad0[0x100];
    s32 picture;
} SaveSlotPanel;

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    s32 title_picture;
} SaveDialog;

extern s32 save_select_gui;
extern SaveSlotPanel save_slot_widgets[];
extern SaveDialog save_dialog;

/* Tears the save select screen down: dismisses any popup, runs the GUI cleanup and frees the
   loaded slot pictures. */
void save_select_shutdown(void) {
    s32 i;

    save_dialog_dismiss_popup();
    if (difficulty_menu_is_open(0) != 0) {
        difficulty_menu_close(0);
    }
    ui_box_detach(0, 0, save_select_gui, 0);
    save_select_release();
    if (save_dialog.unk10 != 0) {
        asset_cache_release_handle(save_dialog.unk10);
        save_dialog.unk10 = 0;
    }
    for (i = 0; i < 4; i++) {
        if (save_slot_widgets[i].picture != 0) {
            asset_cache_release_handle(save_slot_widgets[i].picture);
            save_slot_widgets[i].picture = 0;
        }
    }
    if (save_dialog.title_picture != 0) {
        asset_cache_release_handle(save_dialog.title_picture);
        save_dialog.title_picture = 0;
    }
    ui_menu_enter_pending_page(0);
    joint_pool_update_poses();
}
