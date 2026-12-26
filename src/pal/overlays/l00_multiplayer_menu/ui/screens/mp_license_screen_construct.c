/* PAL version of func_L00_007484D8: two labels are empty. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s32 w[7];
} Ids;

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
} Rec0;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    void *f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
} Rec2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    u8 f48;
    u8 pad49[7];
} Rec3;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    char f54[0xBC];
} Rec;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    void *f48[98];
} WidgetListDesc;

typedef struct {
    char pad0[0x58];
    void *vtable;
    char pad5C[0x238 - 0x5C];
    u32 f238;
    s32 f23C;
    s32 element_id_base;
    char pad244[0x24C - 0x244];
    void *f24C;
} MpLicenseScreen;

extern s32 text_get(s32);
extern void mp_widget_desc_set(void *, u32, s32, void *);
extern void mp_text_row_desc_set(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, void *text_b);
extern void *mp_screen_new(void *);
extern void mp_screen_create_widgets_ntsc(void *, void *);
extern s32 func_L00_00764E60(void);
extern u8 D_L00_004BE3E0[];

static inline void init_r0(Rec0 *p, u32 id, s32 a, s32 b, s32 c, f32 d, s32 e, f32 f, s32 g) {
    p->f0 = -1;
    mp_widget_desc_set(p, id, 0, 0);
    p->f0 = 3;
    p->f40 = a;
    p->f44 = b;
    p->f48 = c;
    p->f4C = d;
    p->f50 = e;
    p->f54 = f;
    p->f58 = g;
}

static inline void init_rec(Rec *p, s32 a, void *b) {
    p->f0 = -1;
    mp_widget_desc_set(p, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(p, 0xFFFFFFFF, 0, 0, a, b);
}

static inline void init_r2(Rec2 *p, s32 a, s32 b, void *c, s32 d, s32 e) {
    p->f0 = -1;
    mp_widget_desc_set(p, 0xFFFFFFFF, 0, 0);
    p->f0 = 0xC;
    p->f40 = a;
    p->f44 = b;
    p->f48 = c;
    p->f4C = d;
    p->f50 = e;
}

static inline void init_r3(Rec3 *p, s32 a, s32 b, u8 c) {
    p->f0 = -1;
    mp_widget_desc_set(p, 0xFFFFFFFF, 0, 0);
    p->f0 = 4;
    p->f40 = a;
    p->f44 = b;
    p->f48 = c;
}

/* Builds a setup screen with a slider, a title, a seven-entry group and several text items, then
   hands them to the menu builder. Returns the screen. */
void *mp_license_screen_construct(MpLicenseScreen *menu) {
    Rec0 slider;
    Rec title;
    s32 q;

    mp_screen_new(menu);
    menu->vtable = D_L00_004BE3E0;
    menu->f238 = 0xFFFFFFFFU;
    menu->f23C = 3;
    menu->element_id_base = 0x46000000;
    menu->f24C = (u8 *)menu + 0x264;
    init_r0(&slider, 0x13, 0x46000012, func_L00_00764E60(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    init_rec(&title, menu->element_id_base | 0x20, (void *)"");
    q = menu->element_id_base;
    {
        Ids ids;
        Ids tmp = { { q | 0x1F, q | 0x1E, q | 0x1D, q | 0x1C, q | 0x1B, q | 0x1A, q | 0x19 } };
        Rec2 group;
        Rec3 bar;
        Rec r4;
        Rec r5;
        Rec r6;
        Rec r7;
        WidgetListDesc desc;
        WidgetListDesc *desc_ptr;

        {
            s32 s2;
            ids = tmp;
            s2 = text_get(0x117C);
            init_r2(&group, q | 6, 7, &ids, 0, s2);
        }
        init_r3(&bar, menu->element_id_base | 3, 0x21, 0);
        init_rec(&r4, menu->element_id_base | 0x18, (void *)"");
        init_rec(&r5, menu->element_id_base | 0x17, (void *)"");
        init_rec(&r6, menu->element_id_base | 0x16, (void *)text_get(0x1399));
        init_rec(&r7, menu->element_id_base | 0x15, (void *)text_get(0x139A));
        desc_ptr = &desc;
        desc.f0 = -1;
        mp_widget_desc_set(desc_ptr, 0xFFFFFFFF, 0, 0);
        desc_ptr->f40 = -1;
        desc.f44 = 8;
        desc.f48[0] = &title;
        desc.f48[1] = &slider;
        desc.f48[2] = &group;
        desc.f48[3] = &bar;
        desc.f48[4] = &r4;
        desc.f48[5] = &r5;
        desc.f48[6] = &r6;
        desc.f48[7] = &r7;
        mp_screen_create_widgets_ntsc(menu, desc_ptr);
    }
    return menu;
}
