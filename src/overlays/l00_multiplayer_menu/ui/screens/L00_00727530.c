#include "common.h"
#include "names/game.h"
#include "names/levels.h"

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
    char _p5C[0x238 - 0x5C];
    u32 f238;
    s32 f23C;
    s32 f240;
    char _p244[0x24C - 0x244];
    void *f24C;
} Screen;

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(void *, u32, s32, char *);
extern void func_L00_0071AE38(void *, u32, s32, s32, s32, s32);
extern void mp_screen_create_widgets(void *, List *);
extern s32 func_L00_00764E60(void);
extern const char *text_get(s32 id);
extern u8 D_004BB6B0[];
/* Empty string read through $gp. */
char D_00220F98__pal[8] = "";

static inline void init_slider(Slider *s, u32 id, s32 label, s32 count, f32 scale, u32 color) {
    s->f0.f0 = -1;
    mp_widget_desc_set(s, id, 0, 0);
    s->f0.f0 = 3;
    s->f40 = label;
    s->f44 = count;
    s->f48 = 0;
    s->f4C = scale;
    s->f50 = 0;
    s->f54 = scale;
    s->f58 = color;
}

static inline void init_text(TextItem *t, u32 id, s32 label, const char *text) {
    t->f0.f0 = -1;
    mp_widget_desc_set(t, 0xFFFFFFFFU, 0, 0);
    func_L00_0071AE38(t, id, 0, 0, label, (s32)text);
}

static inline void init_choice(Choice *c, s32 *ids, s32 *values, s32 count, const char *text, s32 mode) {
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
    c->f60 = mode;
    c->f64 = 0;
}

static inline void init_list(List *l) {
    l->f0.f0 = -1;
    mp_widget_desc_set(l, 0xFFFFFFFFU, 0, 0);
    l->f40 = -1;
}

/* Constructs the chat screen: sets its table and widget id base 0x55000000, builds its 14 menu
   items and installs them. */
Screen *func_L00_00727530(Screen *screen) {
    Slider slider;
    TextItem item0;
    TextItem item1;
    TextItem item2;
    TextItem item3;
    TextItem item4;

    mp_screen_new(screen);
    screen->f58 = D_004BB6B0;
    screen->f238 = 0xFFFFFFFF;
    screen->f240 = 0x55000000;
    screen->f23C = 0xA;
    screen->f24C = (u8 *)screen + 0x2884;

    init_slider(&slider, 0x28, screen->f240 | 0x27, func_L00_00764E60(), 1.0f, 0x70B6AB9E);
    init_text(&item0, 0xFFFFFFFFU, screen->f240 | 0x54, D_00220F98__pal);
    init_text(&item1, 0xFFFFFFFFU, screen->f240 | 0x53, 0);
    init_text(&item2, 0xFFFFFFFFU, screen->f240 | 0x51, text_get(0x3108));
    init_text(&item3, 0xFFFFFFFFU, screen->f240 | 0x50, text_get(0x1005));
    init_text(&item4, 0xFFFFFFFFU, screen->f240 | 0x4F, 0);
    {
        s32 ids0[10] = { screen->f240 | 0x4E, screen->f240 | 0x4D, screen->f240 | 0x4C, screen->f240 | 0x4B,
                         screen->f240 | 0x4A, screen->f240 | 0x49, screen->f240 | 0x48, screen->f240 | 0x47,
                         screen->f240 | 0x46, screen->f240 | 0x45 };
        Choice choice0;

        init_choice(&choice0, ids0, 0, 10, 0, 2);
        {
            s32 ids1[10] = { screen->f240 | 0x44, screen->f240 | 0x43, screen->f240 | 0x42, screen->f240 | 0x41,
                             screen->f240 | 0x40, screen->f240 | 0x3F, screen->f240 | 0x3E, screen->f240 | 0x3D,
                             screen->f240 | 0x3C, screen->f240 | 0x3B };
            Choice choice1;

            init_choice(&choice1, ids1, 0, 10, 0, 2);
            {
                s32 ids2[10] = { screen->f240 | 0x3A, screen->f240 | 0x39, screen->f240 | 0x38, screen->f240 | 0x37,
                                 screen->f240 | 0x36, screen->f240 | 0x35, screen->f240 | 0x34, screen->f240 | 0x33,
                                 screen->f240 | 0x32, screen->f240 | 0x31 };
                s32 values2[10] = { 0x16, 0x15, 0x14, 0x13, 0x12, 0x11, 0x10, 0xF, 0xE, 0xD };
                Choice choice2;
                TextItem item5;
                Head separator;
                TextItem item6;
                TextItem item7;
                TextItem item8;
                List list;

                init_choice(&choice2, ids2, values2, 10, 0, 2);
                init_text(&item5, 4, screen->f240 | 0x30, D_00220F98__pal);
                separator.f0 = -1;
                mp_widget_desc_set(&separator, 0xFFFFFFFFU, 0, 0);
                separator.f0 = 0;
                init_text(&item6, 0xFFFFFFFFU, screen->f240 | 0x2F, text_get(0x23DD));
                init_text(&item7, 0xFFFFFFFFU, screen->f240 | 0x2C, text_get(0x124));
                init_text(&item8, 0xFFFFFFFFU, screen->f240 | 0x2B, text_get(0xCD5));
                init_list(&list);
                list.f44 = 14;
                list.f48[0] = &item0;
                list.f48[1] = &slider;
                list.f48[2] = &item1;
                list.f48[3] = &item2;
                list.f48[4] = &item3;
                list.f48[5] = &item4;
                list.f48[6] = &choice0;
                list.f48[7] = &choice1;
                list.f48[8] = &choice2;
                list.f48[9] = &item5;
                list.f48[10] = &separator;
                list.f48[11] = &item6;
                list.f48[12] = &item7;
                list.f48[13] = &item8;
                mp_screen_create_widgets(screen, &list);
            }
        }
    }
    return screen;
}
