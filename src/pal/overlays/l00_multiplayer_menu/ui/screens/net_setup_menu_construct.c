/* PAL version of func_L00_00732418: the label of the second record is empty. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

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
} NetSetupLayout;

typedef struct {
    char pad0[0x58];
    void *vtable;
    char pad5C[0x238 - 0x5C];
    u32 f238;
    s32 f23C;
    s32 gui_id_base;
    char pad244[0x24C - 0x244];
    void *f24C;
    char pad250[0x260 - 0x250];
    s32 state;
    s32 f264;
    s32 f268;
    s32 f26C;
    char pad270[0x139C - 0x270];
    s32 f139C;
    s32 f13A0;
    s32 f13A4;
    u8 f13A8;
} NetSetupMenuInit;

extern s32 text_get(s32);
extern void mp_widget_desc_set(void *, u32, s32, void *);
extern void mp_text_row_desc_set(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, void *text_b);
extern void *mp_screen_new(void *);
extern void mp_screen_create_widgets_ntsc(void *, void *);
extern u8 net_setup_menu_vtable[];
extern char net_setup_empty_label[];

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

static inline void init_t1(Type1 *p, u32 id, s32 a, void *b) {
    p->f0 = -1;
    mp_widget_desc_set(p, id, a, b);
    p->f0 = 0;
}

static inline void init_rec(Rec *p, s32 a, void *b) {
    p->f0 = -1;
    mp_widget_desc_set(p, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(p, 0xFFFFFFFF, 0, 0, a, b);
}

/* Builds the network setup screen: a selection list, four buttons and five two-text items in a
   layout of ten, then puts its state machine in state 1. */
void *net_setup_menu_construct(NetSetupMenuInit *menu) {
    mp_screen_new(menu);
    menu->vtable = net_setup_menu_vtable;
    menu->f238 = 0xFFFFFFFFU;
    menu->f23C = 0x11;
    menu->gui_id_base = 0x59000000;
    menu->f24C = (u8 *)menu + 0x13B0;
    {
        s32 config_ids[7] = { menu->gui_id_base | 0x2D, menu->gui_id_base | 0x2C, menu->gui_id_base | 0x2B, menu->gui_id_base | 0x2A, menu->gui_id_base | 0x28, menu->gui_id_base | 0x27, menu->gui_id_base | 0x26 };
        Rec2 r0;
        Type1 t0;
        Type1 t1;
        Type1 t2;
        Type1 t3;
        Rec r4;
        Rec r5;
        Rec r6;
        Rec r7;
        Rec r8;
        NetSetupLayout layout;
        NetSetupLayout *layout_ptr;

        init_r2(&r0, menu->gui_id_base | 0x10, 7, config_ids, 0, 0);
        init_t1(&t0, 0xD, menu->gui_id_base | 0x22, 0);
        init_t1(&t1, 0xC, menu->gui_id_base | 0x21, 0);
        init_t1(&t2, 0xB, menu->gui_id_base | 0x20, 0);
        init_t1(&t3, 0xA, menu->gui_id_base | 0x1F, 0);
        init_rec(&r4, menu->gui_id_base | 0x1D, net_setup_empty_label);
        init_rec(&r5, menu->gui_id_base | 0x1C, net_setup_empty_label);
        init_rec(&r6, menu->gui_id_base | 0x1B, (void *)text_get(0x12C1));
        init_rec(&r7, menu->gui_id_base | 0x1A, (void *)text_get(0x23C6));
        init_rec(&r8, menu->gui_id_base | 0x19, (void *)text_get(0x23C1));
        layout_ptr = &layout;
        layout.f0 = -1;
        mp_widget_desc_set(layout_ptr, 0xFFFFFFFF, 0, 0);
        layout_ptr->f40 = -1;
        layout.f44 = 0xA;
        layout.f48[0] = &r0;
        layout.f48[1] = &t0;
        layout.f48[2] = &t1;
        layout.f48[3] = &t2;
        layout.f48[4] = &t3;
        layout.f48[5] = &r4;
        layout.f48[6] = &r5;
        layout.f48[7] = &r6;
        layout.f48[8] = &r7;
        layout.f48[9] = &r8;
        mp_screen_create_widgets_ntsc(menu, layout_ptr);
    }
    menu->state = 1;
    menu->f264 = 0;
    menu->f268 = 0;
    menu->f26C = 0;
    menu->f139C = -1;
    menu->f13A0 = -1;
    menu->f13A4 = -1;
    menu->f13A8 = 0;
    return menu;
}
