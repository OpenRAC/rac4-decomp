#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 text_get(s32);
extern void mp_widget_desc_set(void *, u32, s32, s32);
extern void func_L00_0071AE38(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern s32 mp_screen_new(void *);
extern void mp_screen_create_widgets(void *, void *);
extern s32 func_L00_00764E30(s32);
extern char D_004C01F8[];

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
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    s32 f58;
    s32 f5C;
} Slider;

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
} Type4;

// Set up the menu: a header, four sliders, three text items, collected in a list of 8.
Type4 *func_L00_007621C0(Type4 *menu) {
    Type2 h;
    Slider s0;
    Slider s1;
    Slider s2;
    Slider s3;
    Type2 t0;
    Type2 t1;
    Type2 t2;
    Type3 list;
    Type3 *l;
    Slider *p0;
    Slider *p1;
    Slider *p2;
    Slider *p3;
    Type2 *q0;
    Type2 *q1;
    Type2 *q2;
    s32 magic = 0x70B6AB9E;
    s32 three = 3;
    f32 one;

    mp_screen_new(menu);
    one = 1.0f;
    menu->f58 = D_004C01F8;
    menu->f23C = 0xD;
    menu->f240 = 0x55000000;
    menu->f24C = (char *)menu + 0x278;
    h.f0 = -1; mp_widget_desc_set(&h, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(&h, 0xFFFFFFFF, 0, 0, 0x55000018, 0);

    {
        s32 v;
        s32 t;

        v = menu->f240 | 0x17;
        t = func_L00_00764E30(0);
        p0 = &s0;
        p0->f0 = -1; mp_widget_desc_set(p0, 0x10, 0, 0);
        s0.f40 = v;
        s0.f44 = t;
        s0.f0 = three;
        s0.f48 = 0;
        s0.f50 = 0;
        p0->f4C = one;
        p0->f54 = one;
        p0->f58 = magic;
    }

    {
        s32 v;
        s32 t;

        v = menu->f240 | 0x16;
        t = func_L00_00764E30(1);
        p1 = &s1;
        p1->f0 = -1; mp_widget_desc_set(p1, 0xF, 0, 0);
        s1.f40 = v;
        s1.f44 = t;
        s1.f0 = three;
        s1.f48 = 0;
        s1.f50 = 0;
        p1->f4C = one;
        p1->f54 = one;
        p1->f58 = magic;
    }

    {
        s32 v;
        s32 t;

        v = menu->f240 | 0x15;
        t = func_L00_00764E30(2);
        p2 = &s2;
        p2->f0 = -1; mp_widget_desc_set(p2, 0xE, 0, 0);
        s2.f40 = v;
        s2.f44 = t;
        s2.f0 = three;
        s2.f48 = 0;
        s2.f50 = 0;
        p2->f4C = one;
        p2->f54 = one;
        p2->f58 = magic;
    }

    {
        s32 v;
        s32 t;

        v = menu->f240 | 0x14;
        t = func_L00_00764E30(3);
        p3 = &s3;
        p3->f0 = -1; mp_widget_desc_set(p3, 0xD, 0, 0);
        s3.f0 = three;
        s3.f40 = v;
        s3.f44 = t;
        s3.f48 = 0;
        s3.f50 = 0;
        p3->f4C = one;
        p3->f54 = one;
        p3->f58 = magic;
    }

    {
        s32 v;
        s32 t;

        t = text_get(0x32CB);
        q0 = &t0;
        q0->f0 = -1; mp_widget_desc_set(q0, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(q0, 0xFFFFFFFF, 0, 0, 0, t);
    }
    {
        s32 v;
        s32 t;

        v = menu->f240 | 0x13;
        t = text_get(0x32CC);
        q1 = &t1;
        q1->f0 = -1; mp_widget_desc_set(q1, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(q1, 0xFFFFFFFF, 0, 0, v, t);
    }
    {
        s32 v;
        s32 t;

        v = menu->f240 | 0x12;
        t = text_get(0x177);
        q2 = &t2;
        q2->f0 = -1; mp_widget_desc_set(q2, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(q2, 0xFFFFFFFF, 0, 0, v, t);
    }

    l = &list;
    l->f0 = -1; mp_widget_desc_set(l, 0xFFFFFFFF, 0, 0);
    l->f40 = -1;
    list.f44 = 8;
    list.f48[0] = &h;
    list.f48[1] = p0;
    list.f48[2] = p1;
    list.f48[3] = p2;
    list.f48[4] = p3;
    list.f48[5] = q0;
    list.f48[6] = q1;
    list.f48[7] = q2;
    mp_screen_create_widgets(menu, l);
    return menu;
}
