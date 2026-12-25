#include "common.h"
#include "names/pal/levels.h"

typedef struct Head {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
} Head;

typedef struct Slider {
    Head f0;
    s32 f40;
    s32 f44;
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    u32 f58;
    s32 f5C;
} Slider;

typedef struct TextItem {
    Head f0;
    s32 f40;
    char f44[0xCC];
} TextItem;

typedef struct Choice {
    Head f0;
    s32 *f40;
    s32 *f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    const char *f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
} Choice;

typedef struct Toggle {
    Head f0;
    s32 f40;
    s32 f44;
    u8 f48;
    char f49[7];
} Toggle;

typedef struct List {
    Head f0;
    s32 f40;
    s32 f44;
    void *f48[98];
} List;

typedef struct Screen {
    char _p0[0x58];
    void *f58;
    char _p5C[0x23C - 0x5C];
    s32 f23C;
    s32 f240;
    char _p244[0x24C - 0x244];
    void *f24C;
} Screen;

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(void *, u32, s32, char *);
extern void func_L00_0071AE38(void *, u32, s32, s32, s32, s32);
extern void func_L00_0071EE50(void *, List *);
extern s32 func_L00_00764E60(void);
extern const char *func_0045E850(s32 id);
extern u8 D_004BB540[];
extern char D_00220F88[];

static inline void init_slider(Slider *s, u32 id, s32 label, s32 count, f32 scale, u32 color) {
    s->f0.f0 = -1;
    mp_widget_desc_set(s, id, 0, 0);
    s->f0.f0 = 3;
    s->f44 = count;
    s->f40 = label;
    s->f48 = 0;
    s->f4C = scale;
    s->f50 = 0;
    s->f54 = scale;
    s->f58 = color;
}

static inline void init_text(TextItem *t, s32 label, const char *text) {
    t->f0.f0 = -1;
    mp_widget_desc_set(t, 0xFFFFFFFFU, 0, 0);
    func_L00_0071AE38(t, 0xFFFFFFFFU, 0, 0, label, (s32)text);
}

static inline void init_choice(Choice *c, s32 *ids, s32 *values, s32 count, const char *text) {
    c->f0.f0 = -1;
    mp_widget_desc_set(c, 0xFFFFFFFFU, 0, 0);
    c->f0.f0 = 7;
    c->f40 = ids;
    c->f44 = values;
    c->f48 = count;
    c->f4C = 0;
    c->f50 = 0;
    c->f54 = text;
    c->f58 = 0;
    c->f5C = 0;
    c->f60 = -1;
    c->f64 = 0;
}

static inline void init_toggle(Toggle *t, s32 label, s32 text_id) {
    t->f0.f0 = -1;
    mp_widget_desc_set(t, 0xFFFFFFFFU, 0, 0);
    t->f0.f0 = 4;
    t->f40 = label;
    t->f44 = text_id;
    t->f48 = 0;
}

/* Constructs the clan invitation screen: sets its table and widget id base 0x3C000000, builds
   its 12 menu items and installs them. */
Screen *func_L00_00729C68(Screen *screen) {
    Slider slider;
    TextItem item0;
    TextItem item1;
    TextItem item2;

    mp_screen_new(screen);
    screen->f58 = D_004BB540;
    screen->f23C = 7;
    screen->f240 = 0x3C000000;
    screen->f24C = (u8 *)screen + 0x474;

    init_slider(&slider, 0x2D, screen->f240 | 0x2C, func_L00_00764E60(), 1.0f, 0x70B6AB9E);
    init_text(&item0, screen->f240 | 0x46, D_00220F88);
    init_text(&item1, screen->f240 | 0x45, func_0045E850(0xFC9));
    init_text(&item2, screen->f240 | 0x44, func_0045E850(0x2402));
    {
        s32 ids0[8] = { screen->f240 | 0x43, screen->f240 | 0x42, screen->f240 | 0x41, screen->f240 | 0x40,
                        screen->f240 | 0x3F, screen->f240 | 0x3E, screen->f240 | 0x3D, screen->f240 | 0x3C };
        s32 values0[8] = { 0x26, 0x25, 0x24, 0x23, 0x22, 0x21, 0x20, 0x1F };
        Choice choice0;

        init_choice(&choice0, ids0, values0, 8, func_0045E850(0x101D));
        {
            s32 ids1[8] = { screen->f240 | 0x3B, screen->f240 | 0x3A, screen->f240 | 0x39, screen->f240 | 0x38,
                            screen->f240 | 0x37, screen->f240 | 0x36, screen->f240 | 0x35, screen->f240 | 0x34 };
            s32 values1[8] = { 0x15, 0x14, 0x13, 0x12, 0x11, 0x10, 0xF, 0xE };
            Choice choice1;
            Toggle toggle;
            TextItem item3;
            TextItem item4;
            TextItem item5;
            TextItem item6;
            TextItem item7;
            List list;
            List *l;

            init_choice(&choice1, ids1, values1, 8, func_0045E850(0x101A));
            init_toggle(&toggle, screen->f240 | 3, 0x23);
            init_text(&item3, screen->f240 | 0x33, func_0045E850(0xFC9));
            init_text(&item4, screen->f240 | 0x32, func_0045E850(0x23C5));
            init_text(&item5, screen->f240 | 0x31, func_0045E850(0x23BF));
            init_text(&item6, screen->f240 | 0x30, func_0045E850(0x124));
            init_text(&item7, screen->f240 | 0x2F, func_0045E850(0xCD5));
            l = &list;
            l->f0.f0 = -1;
            mp_widget_desc_set(l, 0xFFFFFFFFU, 0, 0);
            l->f40 = -1;
            list.f44 = 12;
            list.f48[0] = &slider;
            list.f48[1] = &item0;
            list.f48[2] = &item1;
            list.f48[3] = &item2;
            list.f48[4] = &choice0;
            list.f48[5] = &choice1;
            list.f48[6] = &toggle;
            list.f48[7] = &item3;
            list.f48[8] = &item4;
            list.f48[9] = &item5;
            list.f48[10] = &item6;
            list.f48[11] = &item7;
            func_L00_0071EE50(screen, l);
        }
    }
    return screen;
}
