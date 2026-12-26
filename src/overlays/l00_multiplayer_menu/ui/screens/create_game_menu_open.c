#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct {
    void *p0, *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8, *p9;
} OptionWidgetArray;
typedef struct {
    u8 pad0[0x20];
    void (*m20)(void *, s32, s32);
    u8 pad24[0x30];
    void (*m54)(void *, s32);
    void (*m58)(void *, s32, f32, f32);
    u8 pad5C[4];
    void (*m60)(void *, s32, s32);
    u8 pad64[0x40];
    void (*mA4)(void *, s32);
    u8 padA8[0x24];
    void (*mCC)(void *, s32);
    u8 padD0[0x18];
    void (*mE8)(void *, u8 *);
    u8 padEC[0x40];
    s32 (*m12C)(void *, s32, ...);
} VTable;
typedef struct {
    u8 pad0[0x58];
    VTable* vtable;
} Obj;
typedef struct {
    s32 a;
    s32 b;
} Pair;
typedef struct {
    Pair items[2];
} Pair2;
typedef struct {
    u8 pad0[0xA0];
    s32 fA0;
    u8 padA4[0xC];
    Obj *fB0;
    Obj *fB4;
    Obj *fB8;
    Obj *fBC;
    Obj *fC0;
    Obj *fC4;
    Obj *fC8;
    Obj *fCC;
    Obj *fD0;
    Obj *fD4;
    Obj *fD8;
    Obj *fDC;
    Obj *fE0;
    Obj *fE4;
    Obj *fE8;
    Obj *fEC;
    Obj *fF0;
    Obj *fF4;
    Obj *fF8;
    Obj *fFC;
    Obj *f100;
    Obj *f104;
    Obj *f108;
    Obj *f10C;
    Obj *f110;
    Obj *f114;
    Obj *f118;
    Obj *f11C;
    Obj *f120;
    Obj *f124;
    Obj *f128;
    Obj *f12C;
    Obj *f130;
    Obj *f134;
    Obj *f138;
    Obj *f13C;
    Obj *f140;
    Obj *f144;
    Obj *f148;
    Obj *f14C;
    Obj *f150;
    Obj *f154;
    u8 pad158[0xE8];
    s32 gui_id_base;
    u8 pad244[0x1C];
    u8 game_name[0x40];
    u8 f2A0;
    s32 settings_block[1];
} CreateGameMenuOpen;

typedef struct {
    u8 pad0[0x38];
    s32 f38;
    u8 pad3C[0x160];
    u8 f19C[1];
} Profile;

extern Pair2 create_game_menu_prompt_labels;
extern void mp_screen_setup_frame(void*, s32, u32);
extern void mp_screen_start_widgets(void*);
extern s32 gui_element_set_text_level(s32, s32);
extern void mp_screen_set_selection(void*, s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void create_game_menu_set_mode_options(void*);
extern void create_game_menu_apply_map(void*);
extern void create_game_menu_update_option_state(void*);
extern void create_game_menu_load_settings(void *, s32 *);
extern Profile online_session_state;
extern u8 *mp_session;
extern u8 D_00220A60;
extern s8 mp_message_deferred_dispatch_enabled;
extern s8 mp_message_prompt_dispatch_enabled;
extern void *libc_strcpy(void *, void *);
extern s32 libc_sprintf(void *, const char *, ...);
extern const char *text_get(s32);
extern void *mp_unread_message_label_set(void *);
extern void *mp_unread_message_icon_set(void *);

/* Open the page: put its controls into their first states, fill in the name, and select the first line. */
void create_game_menu_open(CreateGameMenuOpen *menu) {
    Pair2 label_table;
    s32 i;
    u32 u;
    Obj **widgets;

    mp_screen_setup_frame(menu, 0x2D, 0xFFFFFFFFU);
    mp_screen_start_widgets(menu);

    label_table = create_game_menu_prompt_labels;
    for (u = 0; u < 2; u++) {
        gui_element_set_text_level(menu->gui_id_base | label_table.items[u].a, label_table.items[u].b);
    }

    mp_screen_set_selection(menu, 0x22, 0);

    menu->f13C->vtable->m20(menu->f13C, 4, 0);
    menu->f140->vtable->m20(menu->f140, 4, 0);
    menu->f144->vtable->m20(menu->f144, 4, 0);
    menu->f148->vtable->m20(menu->f148, 2, 0);
    menu->f14C->vtable->m20(menu->f14C, 2, 0);
    menu->f150->vtable->m20(menu->f150, 2, 0);
    menu->f154->vtable->m20(menu->f154, 2, 0);
    menu->fB4->vtable->m20(menu->fB4, 1, 0);
    menu->fB0->vtable->m20(menu->fB0, 1, 0);

    widgets = &menu->fB8;
    for (i = 0; i < 32; i++) {
        widgets[i]->vtable->m54(widgets[i], 0);
        widgets[i]->vtable->m60(widgets[i], 0x40, 1);
    }

    menu->fB8->vtable->m58(menu->fB8, 1, 1.0f, 0.0f);
    menu->fBC->vtable->m58(menu->fBC, 1, 0.25f, 0.0f);
    menu->fC0->vtable->m58(menu->fC0, 1, 0.25f, 0.0f);
    menu->fC4->vtable->m58(menu->fC4, 1, 0.25f, 0.0f);
    menu->fCC->vtable->m58(menu->fCC, 1, 0.25f, 0.0f);
    menu->fD0->vtable->m58(menu->fD0, 1, 0.25f, 0.0f);
    menu->fD4->vtable->m58(menu->fD4, 1, 0.25f, 0.0f);
    menu->f120->vtable->m58(menu->f120, 1, 0.25f, 0.0f);
    menu->f100->vtable->m58(menu->f100, 1, 0.25f, 0.0f);
    menu->f104->vtable->m58(menu->f104, 1, 0.25f, 0.0f);
    menu->f130->vtable->m58(menu->f130, 1, 0.25f, 0.0f);

    gui_element_set_visible(menu->gui_id_base | 0x18, 0);
    gui_element_set_visible(menu->gui_id_base | 0x19, 0);
    gui_element_set_visible(menu->gui_id_base | 0x17, 0);

    menu->fE4->vtable->m20(menu->fE4, 0, 0);
    menu->fE8->vtable->m20(menu->fE8, 0, 0);
    menu->fEC->vtable->m20(menu->fEC, 0, 0);
    menu->fF0->vtable->m20(menu->fF0, 0, 0);
    menu->fF4->vtable->m20(menu->fF4, 0, 0);
    menu->fF8->vtable->m20(menu->fF8, 0, 0);
    menu->fFC->vtable->m20(menu->fFC, 0, 0);
    menu->f100->vtable->m20(menu->f100, 0, 0);
    menu->f104->vtable->m20(menu->f104, 0, 0);
    menu->f108->vtable->m20(menu->f108, 0, 0);
    menu->f10C->vtable->m20(menu->f10C, 0, 0);
    menu->f110->vtable->m20(menu->f110, 0, 0);
    menu->f114->vtable->m20(menu->f114, 0, 0);
    menu->f118->vtable->m20(menu->f118, 0, 0);
    menu->f11C->vtable->m20(menu->f11C, 0, 0);
    menu->f120->vtable->m20(menu->f120, 0, 0);
    menu->f124->vtable->m20(menu->f124, 0, 0);
    menu->f128->vtable->m20(menu->f128, 0, 0);
    menu->f12C->vtable->m20(menu->f12C, 0, 0);
    menu->f130->vtable->m20(menu->f130, 0, 0);
    menu->f134->vtable->m20(menu->f134, 0, 0);
    menu->fC8->vtable->m20(menu->fC8, 0, 0);

    menu->f138->vtable->m12C(menu->f138, 0xA, (OptionWidgetArray){
        menu->fB8, menu->fBC, menu->fC0, menu->fC4, menu->fCC,
        menu->fD0, menu->fD4, menu->fD8, menu->fDC, menu->fE0
    });

    if (menu->f2A0 != 0) {
        u8 *name_end;

        online_session_state.f38++;
        libc_strcpy(menu->game_name, online_session_state.f19C);
        name_end = &menu->game_name[0xE];
        menu->game_name[0xF] = 0;
        while (name_end > menu->game_name && *name_end == ' ') {
            *name_end-- = 0;
        }
        create_game_menu_load_settings(menu, menu->settings_block);
        menu->fC4->vtable->m20(menu->fC4, 3, 0);
    } else {
        s32 player_number;

        online_session_state.f38 = 0;
        player_number = *(s32 *)(mp_session + 0x34) + 4;
        libc_sprintf(menu->game_name, text_get(0x1423), 0xA, player_number);
        menu->fC4->vtable->m20(menu->fC4, 4, 0);
    }

    if (D_00220A60 != 0) {
        menu->fBC->vtable->mCC(menu->fBC, 2);
        menu->f120->vtable->mA4(menu->f120, 1);
        menu->f104->vtable->mA4(menu->f104, 1);
    }
    menu->fB8->vtable->mE8(menu->fB8, menu->game_name);

    create_game_menu_set_mode_options(menu);
    create_game_menu_apply_map(menu);
    create_game_menu_update_option_state(menu);

    gui_element_set_visible(menu->gui_id_base | 0x40, 0);
    gui_element_set_visible(menu->gui_id_base | 0x36, 0);
    if (menu->fA0 == 0x12) {
        menu->fA0 = 0x1B;
    }
    mp_message_deferred_dispatch_enabled = 1;
    mp_message_prompt_dispatch_enabled = 1;
    mp_unread_message_label_set(menu->fB4);
    mp_unread_message_icon_set(menu->fB0);
}
