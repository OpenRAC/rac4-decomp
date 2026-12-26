#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 text_get(s32);
extern void mp_widget_desc_set(void *, u32, s32, s32);
extern void mp_text_row_desc_set(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern s32 mp_screen_new(void *);
extern void mp_screen_create_widgets(void *, void *);
extern s32 mp_four_toggle_screen_label(s32);
extern char mp_four_toggle_screen_vtable[];

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    char f44[0xCC];
} TextDesc;

typedef struct {
    s32 widget_type;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 element_id;
    s32 f44;
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    s32 f58;
    s32 f5C;
} SliderDesc;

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
    char pad5C[0x23C - 0x5C];
    s32 f23C;
    s32 element_id_base;
    char pad244[0x24C - 0x244];
    void *f24C;
} FourToggleScreen;

// Set up the menu: a header, four sliders, three text items, collected in a list of 8.
FourToggleScreen *mp_four_toggle_screen_construct(FourToggleScreen *menu) {
    TextDesc h;
    SliderDesc s0;
    SliderDesc s1;
    SliderDesc s2;
    SliderDesc s3;
    TextDesc t0;
    TextDesc t1;
    TextDesc t2;
    ScreenDesc list;
    ScreenDesc *l;
    SliderDesc *p0;
    SliderDesc *p1;
    SliderDesc *p2;
    SliderDesc *p3;
    TextDesc *q0;
    TextDesc *q1;
    TextDesc *q2;
    s32 magic = 0x70B6AB9E;
    s32 three = 3;
    f32 one;

    mp_screen_new(menu);
    one = 1.0f;
    menu->vtable = mp_four_toggle_screen_vtable;
    menu->f23C = 0xD;
    menu->element_id_base = 0x55000000;
    menu->f24C = (char *)menu + 0x278;
    h.f0 = -1; mp_widget_desc_set(&h, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(&h, 0xFFFFFFFF, 0, 0, 0x55000018, 0);

    {
        s32 v;
        s32 t;

        v = menu->element_id_base | 0x17;
        t = mp_four_toggle_screen_label(0);
        p0 = &s0;
        p0->widget_type = -1; mp_widget_desc_set(p0, 0x10, 0, 0);
        s0.element_id = v;
        s0.f44 = t;
        s0.widget_type = three;
        s0.f48 = 0;
        s0.f50 = 0;
        p0->f4C = one;
        p0->f54 = one;
        p0->f58 = magic;
    }

    {
        s32 v;
        s32 t;

        v = menu->element_id_base | 0x16;
        t = mp_four_toggle_screen_label(1);
        p1 = &s1;
        p1->widget_type = -1; mp_widget_desc_set(p1, 0xF, 0, 0);
        s1.element_id = v;
        s1.f44 = t;
        s1.widget_type = three;
        s1.f48 = 0;
        s1.f50 = 0;
        p1->f4C = one;
        p1->f54 = one;
        p1->f58 = magic;
    }

    {
        s32 v;
        s32 t;

        v = menu->element_id_base | 0x15;
        t = mp_four_toggle_screen_label(2);
        p2 = &s2;
        p2->widget_type = -1; mp_widget_desc_set(p2, 0xE, 0, 0);
        s2.element_id = v;
        s2.f44 = t;
        s2.widget_type = three;
        s2.f48 = 0;
        s2.f50 = 0;
        p2->f4C = one;
        p2->f54 = one;
        p2->f58 = magic;
    }

    {
        s32 v;
        s32 t;

        v = menu->element_id_base | 0x14;
        t = mp_four_toggle_screen_label(3);
        p3 = &s3;
        p3->widget_type = -1; mp_widget_desc_set(p3, 0xD, 0, 0);
        s3.widget_type = three;
        s3.element_id = v;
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
        mp_text_row_desc_set(q0, 0xFFFFFFFF, 0, 0, 0, t);
    }
    {
        s32 v;
        s32 t;

        v = menu->element_id_base | 0x13;
        t = text_get(0x32CC);
        q1 = &t1;
        q1->f0 = -1; mp_widget_desc_set(q1, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(q1, 0xFFFFFFFF, 0, 0, v, t);
    }
    {
        s32 v;
        s32 t;

        v = menu->element_id_base | 0x12;
        t = text_get(0x177);
        q2 = &t2;
        q2->f0 = -1; mp_widget_desc_set(q2, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(q2, 0xFFFFFFFF, 0, 0, v, t);
    }

    l = &list;
    l->f0 = -1; mp_widget_desc_set(l, 0xFFFFFFFF, 0, 0);
    l->f40 = -1;
    list.item_count = 8;
    list.items[0] = &h;
    list.items[1] = p0;
    list.items[2] = p1;
    list.items[3] = p2;
    list.items[4] = p3;
    list.items[5] = q0;
    list.items[6] = q1;
    list.items[7] = q2;
    mp_screen_create_widgets(menu, l);
    return menu;
}
