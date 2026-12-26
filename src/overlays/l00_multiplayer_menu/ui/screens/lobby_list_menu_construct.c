#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_game_settings_construct(void *);
extern void mp_widget_desc_set(void *, u32, s32, void *);
extern void mp_text_row_desc_set(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern s32 mp_screen_new(void);
extern void mp_screen_create_widgets(void *, void *);
extern char mp_lobby_list_empty_label[];
extern char str_host_game[];
extern char str_refresh_list[];
extern char str_debug[];
extern char str_back[];
extern char lobby_list_menu_vtable[];

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
} WidgetDesc;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    char f44[0xCC];
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 item_count;
    void *items[98];
} LayoutDesc;

typedef struct {
    char pad0[0x58];
    void *vtable;
    char pad5C[0x238 - 0x5C];
    u32 f238;
    s32 f23C;
    s32 gui_id_base;
    char pad244[0x24C - 0x244];
    void *f24C;
} LobbyListMenu;

/* Builds the lobby list screen: 19 buttons and three two-text items, gathered into a layout of
   22 entries. */
LobbyListMenu *lobby_list_menu_construct(LobbyListMenu *menu) {
    WidgetDesc i0;
    WidgetDesc i1;
    WidgetDesc i2;
    WidgetDesc i3;
    WidgetDesc i4;
    WidgetDesc i5;
    WidgetDesc i6;
    WidgetDesc i7;
    WidgetDesc i8;
    WidgetDesc i9;
    WidgetDesc i10;
    WidgetDesc i11;
    WidgetDesc i12;
    WidgetDesc i13;
    WidgetDesc i14;
    WidgetDesc i15;
    WidgetDesc i16;
    WidgetDesc i17;
    WidgetDesc i18;
    Type2 j0;
    Type2 j1;
    Type2 j2;
    LayoutDesc layout;
    LayoutDesc *layout_ptr;

    mp_screen_new();
    menu->vtable = lobby_list_menu_vtable;
    mp_game_settings_construct((char *)menu + 0xCC8);
    menu->f23C = 0xF;
    menu->f238 = 0xFFFFFFFF;
    menu->gui_id_base = 0x31000000;
    menu->f24C = (char *)menu + 0x1130;
    i0.f0 = -1; mp_widget_desc_set(&i0, 0x1D, menu->gui_id_base | 0x38, mp_lobby_list_empty_label); i0.f0 = 0;
    i1.f0 = -1; mp_widget_desc_set(&i1, 0x1C, menu->gui_id_base | 0x37, mp_lobby_list_empty_label); i1.f0 = 0;
    i2.f0 = -1; mp_widget_desc_set(&i2, 0x1B, menu->gui_id_base | 0x36, mp_lobby_list_empty_label); i2.f0 = 0;
    i3.f0 = -1; mp_widget_desc_set(&i3, 0x1A, menu->gui_id_base | 0x35, mp_lobby_list_empty_label); i3.f0 = 0;
    i4.f0 = -1; mp_widget_desc_set(&i4, 0x19, menu->gui_id_base | 0x34, mp_lobby_list_empty_label); i4.f0 = 0;
    i5.f0 = -1; mp_widget_desc_set(&i5, 0x18, menu->gui_id_base | 0x33, mp_lobby_list_empty_label); i5.f0 = 0;
    i6.f0 = -1; mp_widget_desc_set(&i6, 0x17, menu->gui_id_base | 0x32, mp_lobby_list_empty_label); i6.f0 = 0;
    i7.f0 = -1; mp_widget_desc_set(&i7, 0x16, menu->gui_id_base | 0x31, mp_lobby_list_empty_label); i7.f0 = 0;
    i8.f0 = -1; mp_widget_desc_set(&i8, 0x13, menu->gui_id_base | 0x30, mp_lobby_list_empty_label); i8.f0 = 0;
    i9.f0 = -1; mp_widget_desc_set(&i9, 0x12, menu->gui_id_base | 0x2F, mp_lobby_list_empty_label); i9.f0 = 0;
    i10.f0 = -1; mp_widget_desc_set(&i10, 0x11, menu->gui_id_base | 0x2E, mp_lobby_list_empty_label); i10.f0 = 0;
    i11.f0 = -1; mp_widget_desc_set(&i11, 0x10, menu->gui_id_base | 0x2D, mp_lobby_list_empty_label); i11.f0 = 0;
    i12.f0 = -1; mp_widget_desc_set(&i12, 0xF, menu->gui_id_base | 0x2C, mp_lobby_list_empty_label); i12.f0 = 0;
    i13.f0 = -1; mp_widget_desc_set(&i13, 0xE, menu->gui_id_base | 0x2B, mp_lobby_list_empty_label); i13.f0 = 0;
    i14.f0 = -1; mp_widget_desc_set(&i14, 0xD, menu->gui_id_base | 0x2A, mp_lobby_list_empty_label); i14.f0 = 0;
    i15.f0 = -1; mp_widget_desc_set(&i15, 0xC, menu->gui_id_base | 0x28, mp_lobby_list_empty_label); i15.f0 = 0;
    i16.f0 = -1; mp_widget_desc_set(&i16, 6, menu->gui_id_base | 0x27, str_host_game); i16.f0 = 0;
    i17.f0 = -1; mp_widget_desc_set(&i17, 5, menu->gui_id_base | 0x26, mp_lobby_list_empty_label); i17.f0 = 0;
    i18.f0 = -1; mp_widget_desc_set(&i18, 4, menu->gui_id_base | 0x25, str_refresh_list); i18.f0 = 0;
    {
        s32 t = menu->gui_id_base | 0x24;
        char *s = str_debug;
        j0.f0 = -1; mp_widget_desc_set(&j0, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&j0, 0xFFFFFFFF, 0, (s32)mp_lobby_list_empty_label, t, (s32)s);
    }
    {
        s32 t = menu->gui_id_base | 0x23;
        char *s = mp_lobby_list_empty_label;
        j1.f0 = -1; mp_widget_desc_set(&j1, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&j1, 0xFFFFFFFF, 0, (s32)mp_lobby_list_empty_label, t, (s32)s);
    }
    {
        s32 t = menu->gui_id_base | 0x22;
        char *s = str_back;
        j2.f0 = -1; mp_widget_desc_set(&j2, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&j2, 0xFFFFFFFF, 0, (s32)mp_lobby_list_empty_label, t, (s32)s);
    }
    layout_ptr = &layout;
    layout_ptr->f0 = -1; mp_widget_desc_set(layout_ptr, 0xFFFFFFFF, 0, 0);
    layout_ptr->f40 = -1;
    layout.items[0] = &i0;
    layout.items[1] = &i1;
    layout.items[2] = &i2;
    layout.items[3] = &i3;
    layout.items[4] = &i4;
    layout.items[5] = &i5;
    layout.items[6] = &i6;
    layout.items[7] = &i7;
    layout.items[8] = &i8;
    layout.items[9] = &i9;
    layout.items[10] = &i10;
    layout.items[11] = &i11;
    layout.items[12] = &i12;
    layout.items[13] = &i13;
    layout.items[14] = &i14;
    layout.items[15] = &i15;
    layout.items[16] = &i16;
    layout.items[17] = &i17;
    layout.items[18] = &i18;
    layout.items[19] = &j0;
    layout.items[20] = &j1;
    layout.items[21] = &j2;
    layout.item_count = 0x16;
    mp_screen_create_widgets(menu, layout_ptr);
    return menu;
}
