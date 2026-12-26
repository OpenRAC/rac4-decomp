#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Widget Widget;
typedef struct {
    u8 pad0[0x20];
    void (*set_state)(Widget *, s32, s32);
    u8 pad24[0x28 - 0x24];
    void (*set_name)(Widget *, void *);
    u8 pad2C[0x64 - 0x2C];
    void (*set_color)(Widget *, s32);
    u8 pad68[0x9C - 0x68];
    void (*set_active)(Widget *, s32);
    void (*set_always_active)(Widget *, s32);
    u8 padA4[0xE8 - 0xA4];
    void (*set_text)(Widget *, void *);
} WidgetMethods;
struct Widget {
    u8 pad0[0x58];
    WidgetMethods *vtable;
};
typedef struct {
    u8 pad0[0xB0];
    Widget *fB0[5];
    Widget *weapon_icons[8];
    Widget *fE4[4];
    u8 padF4[0x104 - 0xF4];
    Widget *f104;
    Widget *f108;
    Widget *f10C;
    Widget *f110;
    Widget *f114;
    Widget *f118;
    Widget *f11C;
    Widget *f120;
    Widget *f124;
    u8 pad128[0x130 - 0x128];
    Widget *f130;
    u8 pad134[0x240 - 0x134];
    s32 gui_id_base;
    u8 pad244[0x27C - 0x244];
    s32 f27C;
    u8 pad280[0x2EC - 0x280];
    u8 option_flags[0x14];
} GameDetailsMenu;

extern s32 libc_memset(void *, s32, s32);
extern void func_0069E868(s32, s32);
extern void func_L00_0069D028(s32, s32);
extern void mp_screen_start_widgets(void *);
extern void mp_screen_setup_frame(void *, s32, u32);
extern void mp_screen_set_image(void *, s32, s32, s32, s32);
extern void game_details_menu_refresh(void *, s32);
extern void game_details_menu_reset_join_button(void *);
extern u8 game_details_blank_text[];

/* Reset the menu page: hide and clear its widgets, tint the rows, then refresh. */
void game_details_menu_open(GameDetailsMenu *arg0) {
    s32 i;
    s32 j;
    Widget **q;

    q = arg0->fB0;

    mp_screen_setup_frame(arg0, 0x2F, 0xFFFFFFFF);
    arg0->fB0[2]->vtable->set_state(arg0->fB0[2], 4, 0);
    arg0->fB0[2]->vtable->set_active(arg0->fB0[2], 1);
    arg0->fB0[2]->vtable->set_always_active(arg0->fB0[2], 1);
    arg0->fB0[3]->vtable->set_state(arg0->fB0[3], 2, 0);
    func_L00_0069D028(arg0->gui_id_base | 0x1A, 0);
    func_L00_0069D028(arg0->gui_id_base | 0x1B, 0);
    func_L00_0069D028(arg0->gui_id_base | 0x19, 0);
    func_L00_0069D028(arg0->gui_id_base | 0x18, 0);
    func_L00_0069D028(arg0->gui_id_base | 0x17, 0);
    func_L00_0069D028(arg0->gui_id_base | 0x16, 0);
    func_L00_0069D028(arg0->gui_id_base | 0x15, 0);
    func_L00_0069D028(arg0->gui_id_base | 0x67, 0);
    arg0->fB0[4]->vtable->set_state(arg0->fB0[4], 1, 0);
    arg0->f130->vtable->set_state(arg0->f130, 1, 0);
    arg0->f104->vtable->set_name(arg0->f104, game_details_blank_text);
    arg0->f108->vtable->set_name(arg0->f108, game_details_blank_text);
    arg0->f10C->vtable->set_name(arg0->f10C, game_details_blank_text);
    arg0->f110->vtable->set_name(arg0->f110, game_details_blank_text);
    arg0->f114->vtable->set_name(arg0->f114, game_details_blank_text);
    arg0->f118->vtable->set_name(arg0->f118, game_details_blank_text);
    arg0->f11C->vtable->set_name(arg0->f11C, game_details_blank_text);
    arg0->f120->vtable->set_name(arg0->f120, game_details_blank_text);
    arg0->f124->vtable->set_name(arg0->f124, game_details_blank_text);
    arg0->f104->vtable->set_text(arg0->f104, game_details_blank_text);
    arg0->f108->vtable->set_text(arg0->f108, game_details_blank_text);
    arg0->f10C->vtable->set_text(arg0->f10C, game_details_blank_text);
    arg0->f110->vtable->set_text(arg0->f110, game_details_blank_text);
    arg0->f114->vtable->set_text(arg0->f114, game_details_blank_text);
    arg0->f118->vtable->set_text(arg0->f118, game_details_blank_text);
    arg0->f11C->vtable->set_text(arg0->f11C, game_details_blank_text);
    arg0->f120->vtable->set_text(arg0->f120, game_details_blank_text);
    arg0->f124->vtable->set_text(arg0->f124, game_details_blank_text);
    func_0069E868(arg0->gui_id_base | 0x35, 0);
    func_0069E868(arg0->gui_id_base | 0x36, 0);
    func_0069E868(arg0->gui_id_base | 0x37, 0);
    func_0069E868(arg0->gui_id_base | 0x38, 0);
    func_0069E868(arg0->gui_id_base | 0x39, 0);
    func_0069E868(arg0->gui_id_base | 0x3A, 0);
    func_0069E868(arg0->gui_id_base | 0x3B, 0);
    func_0069E868(arg0->gui_id_base | 0x3C, 0);
    func_0069E868(arg0->gui_id_base | 0x3D, 0);
    func_0069E868(arg0->gui_id_base | 0x3E, 0);
    func_0069E868(arg0->gui_id_base | 0x3F, 0);
    func_0069E868(arg0->gui_id_base | 0x40, 0);
    func_0069E868(arg0->gui_id_base | 0x42, 0);
    func_0069E868(arg0->gui_id_base | 0x43, 0);
    func_0069E868(arg0->gui_id_base | 0x44, 0);
    func_0069E868(arg0->gui_id_base | 0x45, 0);
    func_0069E868(arg0->gui_id_base | 0x46, 0);
    func_0069E868(arg0->gui_id_base | 0x47, 0);
    func_0069E868(arg0->gui_id_base | 0x48, 0);
    func_0069E868(arg0->gui_id_base | 0x49, 0);
    func_0069E868(arg0->gui_id_base | 0x4A, 0);
    func_0069E868(arg0->gui_id_base | 0x4B, 0);
    func_0069E868(arg0->gui_id_base | 0x4D, 0);
    func_0069E868(arg0->gui_id_base | 0x4E, 0);
    mp_screen_set_image(arg0, 0x43, 1, 0x2E, 0x2D);
    for (i = 0; i < 8; i++) {
        arg0->weapon_icons[i]->vtable->set_color(arg0->weapon_icons[i], 0x80404040);
    }
    for (j = 0; j < 4; j++) {
        q[13 + j]->vtable->set_color(q[13 + j], 0x80404040);
    }
    mp_screen_start_widgets(arg0);
    arg0->f27C = -1;
    libc_memset(arg0->option_flags, 0, 0x14);
    game_details_menu_refresh(arg0, 1);
    game_details_menu_reset_join_button(arg0);
}
