#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_005C9F50(s32);
extern void mp_widget_desc_set(void *, u32, s32, void *);
extern void mp_text_row_desc_set(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern s32 mp_screen_new(void *);
extern void mp_screen_create_widgets(void *, void *);
extern char mp_profile_menu_vtable[];

s32 mp_profile_card_next_step = 0;
u8 mp_profile_menu_card_step_pending = 0;

typedef struct {
    s32 widget_type;
    s32 f4;
    s32 f8;
    char fC[0x34];
} WidgetDesc;

typedef struct {
    s32 widget_type;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    u8 f48;
    char f49[7];
} TwoTextDesc;

typedef struct {
    s32 widget_type;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    char f44[0xCC];
} TextDesc;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 item_count;
    void *items[98];
} ScreenDesc;

typedef struct {
    char pad0[0x58];
    void *vtable;
    char pad5C[0x230 - 0x5C];
    s32 f230;
    char pad234[0x23C - 0x234];
    s32 f23C;
    s32 element_id_base;
    char pad244[0x24C - 0x244];
    void *f24C;
    char pad250[0x264 - 0x250];
    u8 f264;
    char pad265[0x2E0 - 0x265];
    u8 f2E0;
} ProfileMenuScreen;

// Set up the menu: build one header, five two-text items and six text items
// on the stack, collect them in a list of 12 and hand it to `mp_screen_create_widgets`.
ProfileMenuScreen *mp_profile_menu_construct(ProfileMenuScreen *screen) {
    TwoTextDesc a;
    TextDesc j0;
    WidgetDesc i0;
    WidgetDesc i1;
    WidgetDesc i2;
    WidgetDesc i3;
    WidgetDesc i4;
    WidgetDesc i5;
    TextDesc j1;
    TextDesc j2;
    TextDesc j3;
    TextDesc j4;
    ScreenDesc list;
    ScreenDesc *l;
    s32 c = 0x32000014;

    mp_screen_new(screen);
    screen->vtable = mp_profile_menu_vtable;
    screen->f2E0 = 1;
    screen->f23C = 0x20;
    screen->element_id_base = 0x32000000;
    screen->f24C = (char *)screen + 0x2EC;
    a.widget_type = -1; mp_widget_desc_set(&a, 0xFFFFFFFF, 0, 0);
    a.widget_type = 4;
    a.f40 = c;
    a.f44 = -1;
    a.f48 = 0;
    {
        s32 t = screen->element_id_base | 0x20;
        s32 s = func_L00_005C9F50(0x12C4);
        j0.widget_type = -1; mp_widget_desc_set(&j0, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&j0, 0xFFFFFFFF, 0, 0, t, s);
    }
    i0.widget_type = -1; mp_widget_desc_set(&i0, 0xE, screen->element_id_base | 0x1F, 0); i0.widget_type = 0;
    i1.widget_type = -1; mp_widget_desc_set(&i1, 0xD, screen->element_id_base | 0x1E, 0); i1.widget_type = 0;
    i2.widget_type = -1; mp_widget_desc_set(&i2, 0xC, screen->element_id_base | 0x1D, 0); i2.widget_type = 0;
    i3.widget_type = -1; mp_widget_desc_set(&i3, 0xB, screen->element_id_base | 0x1C, 0); i3.widget_type = 0;
    i4.widget_type = -1; mp_widget_desc_set(&i4, 0xA, screen->element_id_base | 0x1B, 0); i4.widget_type = 0;
    i5.widget_type = -1; mp_widget_desc_set(&i5, 9, screen->element_id_base | 0x1A, 0); i5.widget_type = 0;
    {
        s32 t = screen->element_id_base | 0x19;
        s32 s = func_L00_005C9F50(0x2EE1);
        j1.widget_type = -1; mp_widget_desc_set(&j1, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&j1, 0xFFFFFFFF, 0, 0, t, s);
    }
    {
        s32 t = screen->element_id_base | 0x18;
        s32 s = func_L00_005C9F50(0xFD6);
        j2.widget_type = -1; mp_widget_desc_set(&j2, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&j2, 0xFFFFFFFF, 0, 0, t, s);
    }
    {
        s32 t = screen->element_id_base | 0x17;
        s32 s = func_L00_005C9F50(0x2ED4);
        j3.widget_type = -1; mp_widget_desc_set(&j3, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&j3, 0xFFFFFFFF, 0, 0, t, s);
    }
    {
        s32 t = screen->element_id_base | 0x16;
        s32 s = func_L00_005C9F50(0x23C1);
        j4.widget_type = -1; mp_widget_desc_set(&j4, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&j4, 0xFFFFFFFF, 0, 0, t, s);
    }
    l = &list;
    l->f0 = -1; mp_widget_desc_set(l, 0xFFFFFFFF, 0, 0);
    l->f40 = -1;
    list.item_count = 0xC;
    list.items[0] = &a;
    list.items[1] = &j0;
    list.items[2] = &i0;
    list.items[3] = &i1;
    list.items[4] = &i2;
    list.items[5] = &i3;
    list.items[6] = &i4;
    list.items[7] = &i5;
    list.items[8] = &j1;
    list.items[9] = &j2;
    list.items[10] = &j3;
    list.items[11] = &j4;
    mp_screen_create_widgets(screen, l);
    screen->f264 = 0;
    screen->f230 = 2;
    if (mp_profile_menu_card_step_pending != 0) {
        mp_profile_menu_card_step_pending = 0;
        mp_profile_card_next_step = 4;
    }
    return screen;
}

extern s32 func_L00_005F5068(s32, s32, s32, u32, u32);
extern s32 memcard_card_type[];
extern u32 frontend_return_screen;

/* If the card type is 2, requests game state 0x10 with option 3, sets `frontend_return_screen` to 6 and calls
   the object's method at vtable +0x140. Stores 3 in `mp_profile_card_next_step` and returns it. */
s32 func_L00_00754DA0(s32 object) {
    s32 result = 3;
    if (memcard_card_type[0] == 2) {
        func_L00_005F5068(16, 1, 3, 0, 0);
        frontend_return_screen = 6;
        (*(void (**)(s32))(*(u32 *)(object + 0x58) + 0x140))(object);
        result = 3;
    }
    mp_profile_card_next_step = result;
    return result;
}
