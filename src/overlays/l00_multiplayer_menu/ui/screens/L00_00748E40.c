#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32);
extern void mp_widget_desc_set(void *, u32, s32, void *);
extern void func_L00_0071AE38(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern s32 mp_screen_new(void *);
extern void mp_screen_create_widgets(void *, void *);
extern char D_004BE588[];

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
    char pad5C[0x23C - 0x5C];
    s32 f23C;
    s32 f240;
    char pad244[0x24C - 0x244];
    void *f24C;
    char pad250[0x660 - 0x250];
    s32 count;
    s32 first;
    s32 selected;
    char pad66C[0x674 - 0x66C];
    u8 f674;
} Type4;

/* Builds the scrolling list popup: six row buttons and two text items, with the list empty.
   Returns the screen. */
Type4 *func_L00_00748E40(Type4 *menu) {
    Type2 a;
    Type1 i0;
    Type1 i1;
    Type1 i2;
    Type1 i3;
    Type1 i4;
    Type1 i5;
    Type2 j0;
    Type2 j1;
    Type3 desc;
    Type3 *desc_ptr;

    mp_screen_new(menu);
    menu->f58 = D_004BE588;
    menu->f674 = 1;
    menu->f23C = 0x1E;
    menu->f240 = 0x55000000;
    menu->f24C = (char *)menu + 0x678;
    menu->count = 0;
    menu->first = 0;
    menu->selected = 0;
    a.f0 = -1; mp_widget_desc_set(&a, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(&a, 0xFFFFFFFF, 0, 0, 0x55000022, 0);
    i0.f0 = -1; mp_widget_desc_set(&i0, 0x14, menu->f240 | 0x20, 0); i0.f0 = 0;
    i1.f0 = -1; mp_widget_desc_set(&i1, 0x13, menu->f240 | 0x1F, 0); i1.f0 = 0;
    i2.f0 = -1; mp_widget_desc_set(&i2, 0x12, menu->f240 | 0x1E, 0); i2.f0 = 0;
    i3.f0 = -1; mp_widget_desc_set(&i3, 0x11, menu->f240 | 0x1D, 0); i3.f0 = 0;
    i4.f0 = -1; mp_widget_desc_set(&i4, 0x10, menu->f240 | 0x1C, 0); i4.f0 = 0;
    i5.f0 = -1; mp_widget_desc_set(&i5, 0xF, menu->f240 | 0x1B, 0); i5.f0 = 0;
    {
        s32 t = menu->f240 | 0x1A;
        s32 s = func_L00_005C9F50(0x234F);
        j0.f0 = -1; mp_widget_desc_set(&j0, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&j0, 0xFFFFFFFF, 0, 0, t, s);
    }
    {
        s32 t = menu->f240 | 0x17;
        s32 s = func_L00_005C9F50(0xCD5);
        j1.f0 = -1; mp_widget_desc_set(&j1, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&j1, 0xFFFFFFFF, 0, 0, t, s);
    }
    desc_ptr = &desc;
    desc_ptr->f0 = -1; mp_widget_desc_set(desc_ptr, 0xFFFFFFFF, 0, 0);
    desc_ptr->f40 = -1;
    desc.f44 = 9;
    desc.f48[7] = &j0;
    desc.f48[0] = &a;
    desc.f48[1] = &i0;
    desc.f48[2] = &i1;
    desc.f48[3] = &i2;
    desc.f48[4] = &i3;
    desc.f48[5] = &i4;
    desc.f48[6] = &i5;
    desc.f48[8] = &j1;
    mp_screen_create_widgets(menu, desc_ptr);
    return menu;
}
