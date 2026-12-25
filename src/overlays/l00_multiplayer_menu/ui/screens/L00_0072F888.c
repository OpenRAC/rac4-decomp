#include "common.h"
#include "names/levels.h"

extern s32 func_L00_0070C368(void *);
extern void mp_widget_desc_set(void *, u32, s32, void *);
extern void func_L00_0071AE38(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern s32 mp_screen_new(void);
extern void mp_screen_create_widgets(void *, void *);
extern char D_00220F70[];
extern char D_00220F78[];
extern char D_00220F88[];
extern char D_00220F98[];
extern char D_00220FA0[];
extern char D_004BBF70[];

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
} Type1;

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
    s32 f44;
    void *f48[98];
} Type3;

typedef struct {
    char pad0[0x58];
    void *f58;
    char pad5C[0x238 - 0x5C];
    u32 f238;
    s32 f23C;
    s32 gui_id_base;
    char pad244[0x24C - 0x244];
    void *f24C;
} Type4;

/* Builds the lobby list screen: 19 buttons and three two-text items, gathered into a layout of
   22 entries. */
Type4 *func_L00_0072F888(Type4 *menu) {
    Type1 i0;
    Type1 i1;
    Type1 i2;
    Type1 i3;
    Type1 i4;
    Type1 i5;
    Type1 i6;
    Type1 i7;
    Type1 i8;
    Type1 i9;
    Type1 i10;
    Type1 i11;
    Type1 i12;
    Type1 i13;
    Type1 i14;
    Type1 i15;
    Type1 i16;
    Type1 i17;
    Type1 i18;
    Type2 j0;
    Type2 j1;
    Type2 j2;
    Type3 layout;
    Type3 *layout_ptr;

    mp_screen_new();
    menu->f58 = D_004BBF70;
    func_L00_0070C368((char *)menu + 0xCC8);
    menu->f23C = 0xF;
    menu->f238 = 0xFFFFFFFF;
    menu->gui_id_base = 0x31000000;
    menu->f24C = (char *)menu + 0x1130;
    i0.f0 = -1; mp_widget_desc_set(&i0, 0x1D, menu->gui_id_base | 0x38, D_00220F70); i0.f0 = 0;
    i1.f0 = -1; mp_widget_desc_set(&i1, 0x1C, menu->gui_id_base | 0x37, D_00220F70); i1.f0 = 0;
    i2.f0 = -1; mp_widget_desc_set(&i2, 0x1B, menu->gui_id_base | 0x36, D_00220F70); i2.f0 = 0;
    i3.f0 = -1; mp_widget_desc_set(&i3, 0x1A, menu->gui_id_base | 0x35, D_00220F70); i3.f0 = 0;
    i4.f0 = -1; mp_widget_desc_set(&i4, 0x19, menu->gui_id_base | 0x34, D_00220F70); i4.f0 = 0;
    i5.f0 = -1; mp_widget_desc_set(&i5, 0x18, menu->gui_id_base | 0x33, D_00220F70); i5.f0 = 0;
    i6.f0 = -1; mp_widget_desc_set(&i6, 0x17, menu->gui_id_base | 0x32, D_00220F70); i6.f0 = 0;
    i7.f0 = -1; mp_widget_desc_set(&i7, 0x16, menu->gui_id_base | 0x31, D_00220F70); i7.f0 = 0;
    i8.f0 = -1; mp_widget_desc_set(&i8, 0x13, menu->gui_id_base | 0x30, D_00220F70); i8.f0 = 0;
    i9.f0 = -1; mp_widget_desc_set(&i9, 0x12, menu->gui_id_base | 0x2F, D_00220F70); i9.f0 = 0;
    i10.f0 = -1; mp_widget_desc_set(&i10, 0x11, menu->gui_id_base | 0x2E, D_00220F70); i10.f0 = 0;
    i11.f0 = -1; mp_widget_desc_set(&i11, 0x10, menu->gui_id_base | 0x2D, D_00220F70); i11.f0 = 0;
    i12.f0 = -1; mp_widget_desc_set(&i12, 0xF, menu->gui_id_base | 0x2C, D_00220F70); i12.f0 = 0;
    i13.f0 = -1; mp_widget_desc_set(&i13, 0xE, menu->gui_id_base | 0x2B, D_00220F70); i13.f0 = 0;
    i14.f0 = -1; mp_widget_desc_set(&i14, 0xD, menu->gui_id_base | 0x2A, D_00220F70); i14.f0 = 0;
    i15.f0 = -1; mp_widget_desc_set(&i15, 0xC, menu->gui_id_base | 0x28, D_00220F70); i15.f0 = 0;
    i16.f0 = -1; mp_widget_desc_set(&i16, 6, menu->gui_id_base | 0x27, D_00220F78); i16.f0 = 0;
    i17.f0 = -1; mp_widget_desc_set(&i17, 5, menu->gui_id_base | 0x26, D_00220F70); i17.f0 = 0;
    i18.f0 = -1; mp_widget_desc_set(&i18, 4, menu->gui_id_base | 0x25, D_00220F88); i18.f0 = 0;
    {
        s32 t = menu->gui_id_base | 0x24;
        char *s = D_00220F98;
        j0.f0 = -1; mp_widget_desc_set(&j0, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&j0, 0xFFFFFFFF, 0, (s32)D_00220F70, t, (s32)s);
    }
    {
        s32 t = menu->gui_id_base | 0x23;
        char *s = D_00220F70;
        j1.f0 = -1; mp_widget_desc_set(&j1, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&j1, 0xFFFFFFFF, 0, (s32)D_00220F70, t, (s32)s);
    }
    {
        s32 t = menu->gui_id_base | 0x22;
        char *s = D_00220FA0;
        j2.f0 = -1; mp_widget_desc_set(&j2, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&j2, 0xFFFFFFFF, 0, (s32)D_00220F70, t, (s32)s);
    }
    layout_ptr = &layout;
    layout_ptr->f0 = -1; mp_widget_desc_set(layout_ptr, 0xFFFFFFFF, 0, 0);
    layout_ptr->f40 = -1;
    layout.f48[0] = &i0;
    layout.f48[1] = &i1;
    layout.f48[2] = &i2;
    layout.f48[3] = &i3;
    layout.f48[4] = &i4;
    layout.f48[5] = &i5;
    layout.f48[6] = &i6;
    layout.f48[7] = &i7;
    layout.f48[8] = &i8;
    layout.f48[9] = &i9;
    layout.f48[10] = &i10;
    layout.f48[11] = &i11;
    layout.f48[12] = &i12;
    layout.f48[13] = &i13;
    layout.f48[14] = &i14;
    layout.f48[15] = &i15;
    layout.f48[16] = &i16;
    layout.f48[17] = &i17;
    layout.f48[18] = &i18;
    layout.f48[19] = &j0;
    layout.f48[20] = &j1;
    layout.f48[21] = &j2;
    layout.f44 = 0x16;
    mp_screen_create_widgets(menu, layout_ptr);
    return menu;
}
