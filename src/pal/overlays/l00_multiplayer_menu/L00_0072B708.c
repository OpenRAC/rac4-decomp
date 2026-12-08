#include "common.h"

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

extern void *func_L00_0071AEF0(void *);
extern void func_L00_0071ADF0(void *, u32, s32, char *);
extern void func_L00_0071AE38(void *, u32, s32, s32, s32, s32);
extern void func_L00_0071EE50(void *, List *);
extern s32 func_L00_00764E60(void);
extern const char *func_0045E850(s32 id);
extern u8 D_004BB7B0[];
/* Empty string read through $gp. */
char D_00220F98__pal[8] = "";

static inline void init_slider(Slider *s, u32 id, s32 label, s32 count, f32 scale, u32 color) {
    s->f0.f0 = -1;
    func_L00_0071ADF0(s, id, 0, 0);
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
    func_L00_0071ADF0(t, 0xFFFFFFFFU, 0, 0);
    func_L00_0071AE38(t, id, 0, 0, label, (s32)text);
}

static inline void init_choice(Choice *c, s32 *ids, s32 *values, s32 count, const char *text, s32 mode) {
    c->f0.f0 = -1;
    func_L00_0071ADF0(c, 0xFFFFFFFFU, 0, 0);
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
    func_L00_0071ADF0(l, 0xFFFFFFFFU, 0, 0);
    l->f40 = -1;
}

/* Build the screen: a slider, five text items, three ten-way choices, a
   text item, a separator and three more text items, collected in a list of
   fourteen for func_L00_0071EE50. */
Screen *func_L00_0072B708(Screen *arg0) {
    Slider slider;
    TextItem item0;
    TextItem item1;
    TextItem item2;
    TextItem item3;
    TextItem item4;

    func_L00_0071AEF0(arg0);
    arg0->f58 = D_004BB7B0;
    arg0->f238 = 0xFFFFFFFF;
    arg0->f240 = 0x55000000;
    arg0->f23C = 0xA;
    arg0->f24C = (u8 *)arg0 + 0x2884;

    init_slider(&slider, 0x28, arg0->f240 | 0x27, func_L00_00764E60(), 1.0f, 0x70B6AB9E);
    init_text(&item0, 0xFFFFFFFFU, arg0->f240 | 0x54, D_00220F98__pal);
    init_text(&item1, 0xFFFFFFFFU, arg0->f240 | 0x53, 0);
    init_text(&item2, 0xFFFFFFFFU, arg0->f240 | 0x51, func_0045E850(0x3108));
    init_text(&item3, 0xFFFFFFFFU, arg0->f240 | 0x50, func_0045E850(0x1005));
    init_text(&item4, 0xFFFFFFFFU, arg0->f240 | 0x4F, 0);
    {
        s32 ids0[10] = { arg0->f240 | 0x4E, arg0->f240 | 0x4D, arg0->f240 | 0x4C, arg0->f240 | 0x4B,
                         arg0->f240 | 0x4A, arg0->f240 | 0x49, arg0->f240 | 0x48, arg0->f240 | 0x47,
                         arg0->f240 | 0x46, arg0->f240 | 0x45 };
        Choice choice0;

        init_choice(&choice0, ids0, 0, 10, 0, 2);
        {
            s32 ids1[10] = { arg0->f240 | 0x44, arg0->f240 | 0x43, arg0->f240 | 0x42, arg0->f240 | 0x41,
                             arg0->f240 | 0x40, arg0->f240 | 0x3F, arg0->f240 | 0x3E, arg0->f240 | 0x3D,
                             arg0->f240 | 0x3C, arg0->f240 | 0x3B };
            Choice choice1;

            init_choice(&choice1, ids1, 0, 10, 0, 2);
            {
                s32 ids2[10] = { arg0->f240 | 0x3A, arg0->f240 | 0x39, arg0->f240 | 0x38, arg0->f240 | 0x37,
                                 arg0->f240 | 0x36, arg0->f240 | 0x35, arg0->f240 | 0x34, arg0->f240 | 0x33,
                                 arg0->f240 | 0x32, arg0->f240 | 0x31 };
                s32 values2[10] = { 0x16, 0x15, 0x14, 0x13, 0x12, 0x11, 0x10, 0xF, 0xE, 0xD };
                Choice choice2;
                TextItem item5;
                Head separator;
                TextItem item6;
                TextItem item7;
                TextItem item8;
                List list;

                init_choice(&choice2, ids2, values2, 10, 0, 2);
                init_text(&item5, 4, arg0->f240 | 0x30, D_00220F98__pal);
                separator.f0 = -1;
                func_L00_0071ADF0(&separator, 0xFFFFFFFFU, 0, 0);
                separator.f0 = 0;
                init_text(&item6, 0xFFFFFFFFU, arg0->f240 | 0x2F, func_0045E850(0x23DD));
                init_text(&item7, 0xFFFFFFFFU, arg0->f240 | 0x2C, func_0045E850(0x124));
                init_text(&item8, 0xFFFFFFFFU, arg0->f240 | 0x2B, func_0045E850(0xCD5));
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
                func_L00_0071EE50(arg0, &list);
            }
        }
    }
    return arg0;
}
