#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern const char *text_get(s32 id);
extern void mp_widget_desc_set(void *, u32, s32, void *);
extern void mp_text_row_desc_set(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern void *mp_screen_new(void *);
extern s32 mp_eight_toggle_screen_label(s32);
extern s32 mp_four_toggle_screen_label(s32);
extern void mp_screen_create_widgets(void *, void *);
extern char mp_game_info_menu_vtable[];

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
} IconDesc;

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
    char pad250[0x288 - 0x250];
    char f288[1];
} GameInfoScreen;

static inline void init_value(IconDesc *p, s32 t, s32 n) {
    p->widget_type = -1;
    mp_widget_desc_set(p, 0xFFFFFFFF, 0, 0);
    p->widget_type = 3;
    p->element_id = t;
    p->f44 = n;
    p->f48 = 0;
    p->f50 = 0;
    p->f4C = 1.0f;
    p->f54 = 1.0f;
    p->f58 = 0x70B6AB9E;
}

/* Constructor of the game info page: builds thirteen text rows and thirteen icons on the stack
   and passes the list of 26 to the base page setup. Returns the page. */
GameInfoScreen *mp_game_info_menu_construct(GameInfoScreen *page) {
    TextDesc r0;
    TextDesc r1;
    TextDesc r2;
    TextDesc r3;
    TextDesc r4;
    TextDesc r5;
    TextDesc r6;
    TextDesc r7;
    TextDesc r8;
    TextDesc r9;
    TextDesc r10;
    TextDesc r11;
    TextDesc r12;
    IconDesc v0;
    IconDesc v1;
    IconDesc v2;
    IconDesc v3;
    IconDesc v4;
    IconDesc v5;
    IconDesc v6;
    IconDesc v7;
    IconDesc v8;
    IconDesc v9;
    IconDesc v10;
    IconDesc v11;
    IconDesc v12;
    ScreenDesc list;
    ScreenDesc *l;

    mp_screen_new(page);
    page->vtable = mp_game_info_menu_vtable;
    page->f23C = 2;
    page->element_id_base = 0x43000000;
    page->f24C = page->f288;
    {
        s32 s = (s32)text_get(0x2440);
        r0.f0 = -1;
        mp_widget_desc_set(&r0, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&r0, 0xFFFFFFFF, 0, 0, 0x43000032, s);
    }
    {
        s32 t = page->element_id_base | 0x1B;
        s32 s = (s32)text_get(0xCD5);
        r1.f0 = -1;
        mp_widget_desc_set(&r1, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&r1, 0xFFFFFFFF, 0, 0, t, s);
    }
    {
        s32 u = page->element_id_base | 0x31;
        s32 t = page->element_id_base | 0x26;
        r2.f0 = -1;
        mp_widget_desc_set(&r2, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&r2, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->element_id_base | 0x30;
        s32 t = page->element_id_base | 0x25;
        r3.f0 = -1;
        mp_widget_desc_set(&r3, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&r3, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->element_id_base | 0x2F;
        s32 t = page->element_id_base | 0x24;
        r4.f0 = -1;
        mp_widget_desc_set(&r4, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&r4, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->element_id_base | 0x2E;
        s32 t = page->element_id_base | 0x22;
        r5.f0 = -1;
        mp_widget_desc_set(&r5, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&r5, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->element_id_base | 0x2D;
        s32 t = page->element_id_base | 0x21;
        r6.f0 = -1;
        mp_widget_desc_set(&r6, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&r6, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->element_id_base | 0x2C;
        s32 t = page->element_id_base | 0x20;
        r7.f0 = -1;
        mp_widget_desc_set(&r7, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&r7, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->element_id_base | 0x2B;
        s32 t = page->element_id_base | 0x1F;
        r8.f0 = -1;
        mp_widget_desc_set(&r8, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&r8, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->element_id_base | 0x2A;
        s32 t = page->element_id_base | 0x1E;
        r9.f0 = -1;
        mp_widget_desc_set(&r9, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&r9, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->element_id_base | 0x28;
        s32 t = page->element_id_base | 0x1D;
        r10.f0 = -1;
        mp_widget_desc_set(&r10, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&r10, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->element_id_base | 0x27;
        s32 t = page->element_id_base | 0x1C;
        r11.f0 = -1;
        mp_widget_desc_set(&r11, 0xFFFFFFFF, 0, 0);
        mp_text_row_desc_set(&r11, 0xFFFFFFFF, u, 0, t, 0);
    }
    r12.f0 = -1;
    mp_widget_desc_set(&r12, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(&r12, 0xFFFFFFFF, 0, 0, 0, 0);
    init_value(&v0, page->element_id_base | 0x23, 0x7571);
    init_value(&v1, page->element_id_base | 0x19, mp_eight_toggle_screen_label(0));
    init_value(&v2, page->element_id_base | 0x18, mp_eight_toggle_screen_label(1));
    init_value(&v3, page->element_id_base | 0x17, mp_eight_toggle_screen_label(2));
    init_value(&v4, page->element_id_base | 0x16, mp_eight_toggle_screen_label(3));
    init_value(&v5, page->element_id_base | 0x15, mp_eight_toggle_screen_label(4));
    init_value(&v6, page->element_id_base | 0x14, mp_eight_toggle_screen_label(5));
    init_value(&v7, page->element_id_base | 0x13, mp_eight_toggle_screen_label(6));
    init_value(&v8, page->element_id_base | 0x12, mp_eight_toggle_screen_label(7));
    init_value(&v9, page->element_id_base | 0x11, mp_four_toggle_screen_label(0));
    init_value(&v10, page->element_id_base | 0x10, mp_four_toggle_screen_label(1));
    init_value(&v11, page->element_id_base | 0xF, mp_four_toggle_screen_label(2));
    init_value(&v12, page->element_id_base | 0xE, mp_four_toggle_screen_label(3));
    l = &list;
    l->f0 = -1;
    mp_widget_desc_set(l, 0xFFFFFFFF, 0, 0);
    l->f40 = -1;
    list.item_count = 0x1A;
    list.items[0] = &r0;
    list.items[1] = &r1;
    list.items[2] = &r2;
    list.items[3] = &r3;
    list.items[4] = &r4;
    list.items[5] = &r5;
    list.items[6] = &r6;
    list.items[7] = &r7;
    list.items[8] = &r8;
    list.items[9] = &r9;
    list.items[10] = &r10;
    list.items[11] = &r11;
    list.items[12] = &r12;
    list.items[13] = &v0;
    list.items[14] = &v1;
    list.items[15] = &v2;
    list.items[16] = &v3;
    list.items[17] = &v4;
    list.items[18] = &v5;
    list.items[19] = &v6;
    list.items[20] = &v7;
    list.items[21] = &v8;
    list.items[22] = &v9;
    list.items[23] = &v10;
    list.items[24] = &v11;
    list.items[25] = &v12;
    mp_screen_create_widgets(page, l);
    return page;
}
