#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Widget60 {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40;
    s32 f44;
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    s32 f58;
    u8 pad5C[4];
} Widget60;

typedef struct Widget110 {
    s32 f0;
    u8 pad4[0x10C];
} Widget110;

typedef struct Widget70 {
    s32 f0;
    u8 pad4[0x3C];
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
    u8 pad68[8];
} Widget70;

typedef struct Widget40 {
    s32 f0;
    u8 pad4[0x3C];
} Widget40;

typedef struct LayoutDesc {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40;
    s32 item_count;
    void *items[96];
} LayoutDesc;

typedef struct IgnoreMenu {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x1E0];
    s32 f23C;
    s32 gui_id_base;
    u8 pad244[8];
    void *f24C;
    u8 pad250[0x2528];
    u8 f2778;
} IgnoreMenu;

extern void mp_screen_new(IgnoreMenu *);
extern s32 func_L00_00764E60(void);
extern void mp_widget_desc_set(void *, u32, s32, const char *);
extern void mp_text_row_desc_set(void *, u32, s32, const char *, s32, const char *);
extern const char *text_get(s32);
extern void mp_screen_create_widgets(IgnoreMenu *, LayoutDesc *);

extern u32 ignore_menu_vtable_l00[];
extern char ignore_menu_blank_text[];

/* Initializes a type 3 widget with its id, message and value, scale 1.0 and color 0x70B6AB9E. */
static __inline__ void init_w60(Widget60 *w, u32 id, s32 f40, s32 f44) {
    w->f0 = -1;
    mp_widget_desc_set(w, id, 0, NULL);
    w->f0 = 3;
    w->f40 = f40;
    w->f44 = f44;
    w->f48 = 0;
    w->f50 = 0;
    w->f4C = 1.0f;
    w->f54 = 1.0f;
    w->f58 = 0x70B6AB9E;
}

/* Initializes a two-line widget with its id and both messages and texts. */
static __inline__ void init_w110(Widget110 *w, u32 id, s32 msg1, const char *str1, s32 msg2, const char *str2) {
    w->f0 = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, NULL);
    mp_text_row_desc_set(w, id, msg1, str1, msg2, str2);
}

/* Initializes a type 7 selector widget with its message list, id list, count and text. */
static __inline__ void init_w70(Widget70 *w, s32 *a, s32 *b, s32 n, const char *str) {
    w->f0 = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, NULL);
    w->f0 = 7;
    w->f40 = a;
    w->f44 = b;
    w->f48 = n;
    w->f54 = str;
    w->f4C = 0;
    w->f50 = 0;
    w->f58 = 0;
    w->f5C = 0;
    w->f60 = -1;
    w->f64 = 0;
}

/* Initializes a type 0 button widget with its id, message and text. */
static __inline__ void init_w40(Widget40 *w, u32 id, s32 msg, const char *str) {
    w->f0 = -1;
    mp_widget_desc_set(w, id, msg, str);
    w->f0 = 0;
}

/* Initializes the item that collects a screen's widgets. */
static __inline__ void init_desc(LayoutDesc *d) {
    d->f0 = -1;
    mp_widget_desc_set(d, 0xFFFFFFFFU, 0, NULL);
    d->f40 = -1;
}

/* Constructs the ignore list screen: two icons, the ignored player list, three buttons and the
   player detail rows. Returns the screen. */
IgnoreMenu *ignore_menu_construct(IgnoreMenu *menu) {
    Widget60 w0;
    Widget110 w1;
    Widget60 w2;
    Widget110 w3;

    mp_screen_new(menu);
    menu->gui_id_base = 0x34000000;
    menu->f23C = 4;
    menu->f24C = (void *)((u8 *)menu + 0x370);
    menu->vtable = ignore_menu_vtable_l00;

    init_w60(&w0, 0x35, 0x34000034, func_L00_00764E60());
    init_w110(&w1, 0xFFFFFFFFU, 0, NULL, menu->gui_id_base | 0x5F, ignore_menu_blank_text);
    init_w60(&w2, 0x42, menu->gui_id_base | 0x42, 0x7571);
    init_w110(&w3, 0xFFFFFFFFU, 0, NULL, menu->gui_id_base | 0x5E, text_get(0xFC2));

    {
        s32 arr2E0[8] = {
            menu->gui_id_base | 0x5C,
            menu->gui_id_base | 0x5B,
            menu->gui_id_base | 0x5A,
            menu->gui_id_base | 0x59,
            menu->gui_id_base | 0x58,
            menu->gui_id_base | 0x57,
            menu->gui_id_base | 0x56,
            menu->gui_id_base | 0x55,
        };
        s32 arr300[8] = { 47, 46, 45, 44, 43, 42, 40, 39 };
        Widget70 w4;
        Widget40 w5;
        Widget40 w6;
        Widget40 w7;
        Widget110 w8, w9, w10, w11, w12, w13, w14, w15, w16, w17, w18, w19, w20, w21, w22, w23, w24;
        LayoutDesc desc;

        init_w70(&w4, arr2E0, arr300, 8, text_get(0x1328));
        init_w40(&w5, 0x1B, menu->gui_id_base | 0x54, text_get(0xF90));
        init_w40(&w6, 0x17, menu->gui_id_base | 0x53, text_get(0xFC1));
        init_w40(&w7, 0x13, menu->gui_id_base | 0x51, text_get(0x10ED));

        init_w110(&w8, 0xFFFFFFFFU, 0, NULL, menu->gui_id_base | 0x5D, text_get(0xF68));
        init_w110(&w9, 0x11, menu->gui_id_base | 0x50, text_get(0xF8A), menu->gui_id_base | 0x46, NULL);
        init_w110(&w10, 0x10, menu->gui_id_base | 0x4F, text_get(0x10FC), menu->gui_id_base | 0x45, NULL);
        init_w110(&w11, 0xF, menu->gui_id_base | 0x4E, text_get(0x1322), menu->gui_id_base | 0x44, NULL);
        init_w110(&w12, 0xE, menu->gui_id_base | 0x4D, text_get(0x1101), menu->gui_id_base | 0x43, NULL);
        init_w110(&w13, 0xD, menu->gui_id_base | 0x4C, text_get(0x160B), menu->gui_id_base | 0x41, NULL);
        init_w110(&w14, 0xC, menu->gui_id_base | 0x4B, text_get(0x12A4), menu->gui_id_base | 0x40, NULL);
        init_w110(&w15, 0xB, menu->gui_id_base | 0x4A, text_get(0x1334), menu->gui_id_base | 0x3F, NULL);
        init_w110(&w16, 0xA, menu->gui_id_base | 0x49, text_get(0x1335), menu->gui_id_base | 0x3E, NULL);
        init_w110(&w17, 0x9, menu->gui_id_base | 0x48, text_get(0x1336), menu->gui_id_base | 0x3D, NULL);
        init_w110(&w18, 0x8, menu->gui_id_base | 0x47, text_get(0x1337), menu->gui_id_base | 0x3C, NULL);
        init_w110(&w19, 0xFFFFFFFFU, 0, text_get(0x133E), 0, NULL);
        init_w110(&w20, 0xFFFFFFFFU, menu->gui_id_base | 0x3B, text_get(0x10FE), 0, NULL);
        init_w110(&w21, 0xFFFFFFFFU, menu->gui_id_base | 0x3A, text_get(0x3124), 0, NULL);
        init_w110(&w22, 0xFFFFFFFFU, menu->gui_id_base | 0x39, text_get(0x2EE3), 0, NULL);
        init_w110(&w23, 0xFFFFFFFFU, menu->gui_id_base | 0x38, text_get(0x124), 0, NULL);
        init_w110(&w24, 0xFFFFFFFFU, menu->gui_id_base | 0x37, text_get(0xCD5), 0, NULL);

        init_desc(&desc);
        desc.item_count = 0x19;
        desc.items[0] = &w0;
        desc.items[1] = &w1;
        desc.items[2] = &w2;
        desc.items[3] = &w3;
        desc.items[4] = &w4;
        desc.items[5] = &w5;
        desc.items[6] = &w6;
        desc.items[7] = &w7;
        desc.items[8] = &w8;
        desc.items[9] = &w9;
        desc.items[10] = &w10;
        desc.items[11] = &w11;
        desc.items[12] = &w12;
        desc.items[13] = &w13;
        desc.items[14] = &w14;
        desc.items[15] = &w15;
        desc.items[16] = &w16;
        desc.items[17] = &w17;
        desc.items[18] = &w18;
        desc.items[19] = &w19;
        desc.items[20] = &w20;
        desc.items[21] = &w21;
        desc.items[22] = &w22;
        desc.items[23] = &w23;
        desc.items[24] = &w24;

        mp_screen_create_widgets(menu, &desc);
    }
    return menu;
}
