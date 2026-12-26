#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Widget60 {
    s32 type;
    u8 pad4[0x3C];
    s32 element_id;
    s32 image_index;
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    s32 color;
    u8 pad5C[4];
} Widget60;

typedef struct Widget110 {
    s32 type;
    u8 pad4[0x10C];
} Widget110;

typedef struct Widget70 {
    s32 type;
    u8 pad4[0x3C];
    s32 *row_elements;
    s32 *row_value_elements;
    s32 row_count;
    s32 item_count;
    s32 items;
    const char *title;
    s32 cursor;
    s32 first_visible;
    s32 font_mode;
    s32 clip_width;
    u8 pad68[8];
} Widget70;

typedef struct Widget40 {
    s32 type;
    u8 pad4[0x3C];
} Widget40;

typedef struct ScreenDesc {
    s32 type;
    u8 pad4[0x3C];
    s32 f40;
    s32 widget_count;
    void *widgets[96];
} ScreenDesc;

typedef struct MpScreen {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x1E0];
    s32 f23C;
    s32 widget_id_base;
    u8 pad244[8];
    void *widget_memory;
    u8 pad250[0x2528];
    u8 f2778;
} MpScreen;

extern void mp_screen_new(MpScreen *);
extern s32 func_L00_00764E60(void);
extern void mp_widget_desc_set(void *, u32, s32, const char *);
extern void mp_text_row_desc_set(void *, u32, s32, const char *, s32, const char *);
extern const char *text_get(s32);
extern void mp_screen_create_widgets(MpScreen *, ScreenDesc *);

extern u32 mp_player_list_screen_vtable_l00[];
extern char mp_player_list_blank_text[];

static __inline__ void init_w60(Widget60 *w, u32 id, s32 f40, s32 f44) {
    w->type = -1;
    mp_widget_desc_set(w, id, 0, NULL);
    w->type = 3;
    w->element_id = f40;
    w->image_index = f44;
    w->f48 = 0;
    w->f50 = 0;
    w->f4C = 1.0f;
    w->f54 = 1.0f;
    w->color = 0x70B6AB9E;
}

static __inline__ void init_w110(Widget110 *w, u32 id, s32 msg1, const char *str1, s32 msg2, const char *str2) {
    w->type = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, NULL);
    mp_text_row_desc_set(w, id, msg1, str1, msg2, str2);
}

static __inline__ void init_w70(Widget70 *w, s32 *a, s32 *b, s32 n, const char *str) {
    w->type = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, NULL);
    w->type = 7;
    w->row_elements = a;
    w->row_value_elements = b;
    w->row_count = n;
    w->title = str;
    w->item_count = 0;
    w->items = 0;
    w->cursor = 0;
    w->first_visible = 0;
    w->font_mode = -1;
    w->clip_width = 0;
}

static __inline__ void init_w40(Widget40 *w, u32 id, s32 msg, const char *str) {
    w->type = -1;
    mp_widget_desc_set(w, id, msg, str);
    w->type = 0;
}

static __inline__ void init_desc(ScreenDesc *d) {
    d->type = -1;
    mp_widget_desc_set(d, 0xFFFFFFFFU, 0, NULL);
    d->f40 = -1;
}

/* Constructs the player list screen: a header, pick list, buttons and 24 text widgets built on
   the stack, then creates the widgets. */
MpScreen *mp_player_list_screen_new(MpScreen *screen) {
    Widget60 w0;
    Widget110 w1;
    Widget60 w2;
    Widget110 w3;

    mp_screen_new(screen);
    screen->widget_id_base = 0x34000000;
    screen->f23C = 4;
    screen->widget_memory = &screen->f2778;
    screen->vtable = mp_player_list_screen_vtable_l00;

    init_w60(&w0, 0x35, 0x34000034, func_L00_00764E60());
    init_w110(&w1, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x5F, mp_player_list_blank_text);
    init_w60(&w2, 0x42, screen->widget_id_base | 0x42, 0x7571);
    init_w110(&w3, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x5E, text_get(0xFC1));

    {
        s32 arr2E0[8] = {
            screen->widget_id_base | 0x5C,
            screen->widget_id_base | 0x5B,
            screen->widget_id_base | 0x5A,
            screen->widget_id_base | 0x59,
            screen->widget_id_base | 0x58,
            screen->widget_id_base | 0x57,
            screen->widget_id_base | 0x56,
            screen->widget_id_base | 0x55,
        };
        s32 arr300[8] = { 47, 46, 45, 44, 43, 42, 40, 39 };
        Widget70 w4;
        Widget40 w5;
        Widget40 w6;
        Widget40 w7;
        Widget110 w8, w9, w10, w11, w12, w13, w14, w15, w16, w17, w18, w19, w20, w21, w22, w23, w24;
        ScreenDesc desc;

        init_w70(&w4, arr2E0, arr300, 8, text_get(0x101A));
        init_w40(&w5, 0x1B, screen->widget_id_base | 0x54, text_get(0xF8E));
        init_w40(&w6, 0x17, screen->widget_id_base | 0x53, text_get(0xFC2));
        init_w40(&w7, 0x13, screen->widget_id_base | 0x51, text_get(0x10ED));

        init_w110(&w8, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x5D, text_get(0xF68));
        init_w110(&w9, 0x11, screen->widget_id_base | 0x50, text_get(0xF8A), screen->widget_id_base | 0x46, NULL);
        init_w110(&w10, 0x10, screen->widget_id_base | 0x4F, text_get(0x10FC), screen->widget_id_base | 0x45, NULL);
        init_w110(&w11, 0xF, screen->widget_id_base | 0x4E, text_get(0x1322), screen->widget_id_base | 0x44, NULL);
        init_w110(&w12, 0xE, screen->widget_id_base | 0x4D, text_get(0x1101), screen->widget_id_base | 0x43, NULL);
        init_w110(&w13, 0xD, screen->widget_id_base | 0x4C, text_get(0x160B), screen->widget_id_base | 0x41, NULL);
        init_w110(&w14, 0xC, screen->widget_id_base | 0x4B, text_get(0x12A4), screen->widget_id_base | 0x40, NULL);
        init_w110(&w15, 0xB, screen->widget_id_base | 0x4A, text_get(0x1334), screen->widget_id_base | 0x3F, NULL);
        init_w110(&w16, 0xA, screen->widget_id_base | 0x49, text_get(0x1335), screen->widget_id_base | 0x3E, NULL);
        init_w110(&w17, 0x9, screen->widget_id_base | 0x48, text_get(0x1336), screen->widget_id_base | 0x3D, NULL);
        init_w110(&w18, 0x8, screen->widget_id_base | 0x47, text_get(0x1337), screen->widget_id_base | 0x3C, NULL);
        init_w110(&w19, 0xFFFFFFFFU, 0, text_get(0x133E), 0, NULL);
        init_w110(&w20, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x3B, text_get(0xFC0));
        init_w110(&w21, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x3A, text_get(0x3124));
        init_w110(&w22, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x39, text_get(0x2EE3));
        init_w110(&w23, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x38, text_get(0x124));
        init_w110(&w24, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x37, text_get(0xCD5));

        init_desc(&desc);
        desc.widget_count = 0x19;
        desc.widgets[0] = &w0;
        desc.widgets[1] = &w1;
        desc.widgets[2] = &w2;
        desc.widgets[3] = &w3;
        desc.widgets[4] = &w4;
        desc.widgets[5] = &w5;
        desc.widgets[6] = &w6;
        desc.widgets[7] = &w7;
        desc.widgets[8] = &w8;
        desc.widgets[9] = &w9;
        desc.widgets[10] = &w10;
        desc.widgets[11] = &w11;
        desc.widgets[12] = &w12;
        desc.widgets[13] = &w13;
        desc.widgets[14] = &w14;
        desc.widgets[15] = &w15;
        desc.widgets[16] = &w16;
        desc.widgets[17] = &w17;
        desc.widgets[18] = &w18;
        desc.widgets[19] = &w19;
        desc.widgets[20] = &w20;
        desc.widgets[21] = &w21;
        desc.widgets[22] = &w22;
        desc.widgets[23] = &w23;
        desc.widgets[24] = &w24;

        mp_screen_create_widgets(screen, &desc);
    }
    return screen;
}
