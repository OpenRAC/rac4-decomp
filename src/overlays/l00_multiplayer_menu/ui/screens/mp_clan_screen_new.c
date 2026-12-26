#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_clan_screen_vtable[];
extern u8 mp_clan_empty_label[];

extern void mp_screen_new(void*);
extern s32 func_L00_00764E60(void);
extern void mp_widget_desc_set(void*, u32, s32, void*);
extern void mp_text_row_desc_set(void*, u32, s32, void*, s32, void*);
extern void* text_get(s32);
extern void mp_screen_create_widgets(void*, void*);

typedef struct {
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
} SpriteDesc;

typedef struct {
    s32 type;
    u8 pad4[0x3C];
} LabelDesc;

typedef struct {
    s32 type;
    u8 pad4[0x3C];
    void* row_elements;
    void* row_value_elements;
    s32 row_count;
    s32 item_count;
    s32 items;
    void* title;
    s32 cursor;
    s32 first_visible;
    s32 font_mode;
    s32 clip_width;
    u8 pad68[8];
} ListBoxDesc;

typedef struct {
    s32 type;
    u8 pad4[0x10C];
} TextRowDesc;

typedef struct {
    s32 type;
    u8 pad4[0x3C];
    s32 f40;
    s32 widget_count;
    void* first_widget;
    void* other_widgets[17];
    u8 pad90[0x140];
} Desc;

typedef struct {
    u8 pad0[0x58];
    void* vtable;
    u8 pad5C[0x1E0];
    s32 f23C;
    s32 widget_id_base;
    u8 pad244[8];
    void* widget_memory;
    u8 pad250[0x144];
    u8 f394;
} Arg0;

static __inline__ void init_w60(SpriteDesc* w, u32 a1, s32 a2, s32 a3, s32 a4, f32 a5, s32 a6, f32 a7, s32 a8) {
    w->type = -1;
    mp_widget_desc_set(w, a1, 0, NULL);
    w->element_id = a2;
    w->image_index = a3;
    w->f48 = a4;
    w->f4C = a5;
    w->f50 = a6;
    w->f54 = a7;
    w->color = a8;
    w->type = 3;
}

static __inline__ void init_w110(TextRowDesc* w, u32 a1, s32 a2, void* a3, s32 a4, void* a5) {
    w->type = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, NULL);
    mp_text_row_desc_set(w, a1, a2, a3, a4, a5);
}

static __inline__ void init_w70(ListBoxDesc* w, void* a1, void* a2, s32 a3, void* a4) {
    w->type = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, NULL);
    w->type = 7;
    w->row_elements = a1;
    w->row_value_elements = a2;
    w->row_count = a3;
    w->title = a4;
    w->item_count = 0;
    w->items = 0;
    w->cursor = 0;
    w->first_visible = 0;
    w->font_mode = -1;
    w->clip_width = 0;
}

static __inline__ void init_w40(LabelDesc* w, u32 a1, s32 a2, void* a3) {
    w->type = -1;
    mp_widget_desc_set(w, a1, a2, a3);
    w->type = 0;
}

static __inline__ void init_desc(Desc* d) {
    d->type = -1;
    mp_widget_desc_set(d, 0xFFFFFFFFU, 0, NULL);
    d->f40 = -1;
    d->widget_count = 0;
}

/* Constructs the clan screen: a header, a selector of six, several buttons and text rows, then
   creates the widgets. */
void* mp_clan_screen_new(Arg0* screen) {
    SpriteDesc w0;
    TextRowDesc w60;
    TextRowDesc w170;
    TextRowDesc w280;

    mp_screen_new(screen);
    screen->widget_id_base = 0x38000000;
    screen->f23C = 8;
    screen->widget_memory = &screen->f394;
    screen->vtable = mp_clan_screen_vtable;

    init_w60(&w0, 0x2C, 0x3800002B, func_L00_00764E60(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    init_w110(&w60, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x47, mp_clan_empty_label);
    init_w110(&w170, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x46, text_get(0xFC6));
    init_w110(&w280, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x45, text_get(0xFC6));

    {
        s32 arr390[6] = {
            screen->widget_id_base | 0x43,
            screen->widget_id_base | 0x42,
            screen->widget_id_base | 0x41,
            screen->widget_id_base | 0x40,
            screen->widget_id_base | 0x3F,
            screen->widget_id_base | 0x3E,
        };
        s32 arr3B0[6] = { 36, 35, 34, 33, 32, 31 };
        ListBoxDesc w3D0;
        TextRowDesc w440;
        TextRowDesc w550;
        TextRowDesc w660;
        TextRowDesc w770;
        TextRowDesc w880;
        LabelDesc w990;
        LabelDesc w9D0;
        LabelDesc wA10;
        TextRowDesc wA50;
        TextRowDesc wB60;
        TextRowDesc wC70;
        TextRowDesc wD80;
        TextRowDesc wE90;
        Desc desc;

        init_w70(&w3D0, arr390, arr3B0, 6, text_get(0x101B));
        init_w110(&w440, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x44, text_get(0x1654));
        init_w110(&w550, 9, screen->widget_id_base | 0x3D, text_get(0x1101), screen->widget_id_base | 0x39, NULL);
        init_w110(&w660, 8, screen->widget_id_base | 0x3C, text_get(0x1334), screen->widget_id_base | 0x38, NULL);
        init_w110(&w770, 7, screen->widget_id_base | 0x3B, text_get(0x1336), screen->widget_id_base | 0x37, NULL);
        init_w110(&w880, 6, screen->widget_id_base | 0x3A, text_get(0x3116), screen->widget_id_base | 0x36, NULL);
        init_w40(&w990, 0x13, screen->widget_id_base | 0x35, text_get(0x1171));
        init_w40(&w9D0, 0xF, screen->widget_id_base | 0x34, text_get(0x3118));
        init_w40(&wA10, 0xB, screen->widget_id_base | 0x33, text_get(0x1395));
        init_w110(&wA50, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x32, text_get(0x3119));
        init_w110(&wB60, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x31, text_get(0x23C5));
        init_w110(&wC70, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x30, text_get(0x23BF));
        init_w110(&wD80, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x2F, text_get(0x124));
        init_w110(&wE90, 0xFFFFFFFFU, 0, NULL, screen->widget_id_base | 0x2E, text_get(0xCD5));

        init_desc(&desc);
        desc.widget_count = 0x12;
        desc.first_widget = &w0;
        desc.other_widgets[0] = &w60;
        desc.other_widgets[1] = &w280;
        desc.other_widgets[2] = &w3D0;
        desc.other_widgets[3] = &w170;
        desc.other_widgets[4] = &w440;
        desc.other_widgets[5] = &w550;
        desc.other_widgets[6] = &w660;
        desc.other_widgets[7] = &w770;
        desc.other_widgets[8] = &w880;
        desc.other_widgets[9] = &w990;
        desc.other_widgets[10] = &w9D0;
        desc.other_widgets[11] = &wA10;
        desc.other_widgets[12] = &wA50;
        desc.other_widgets[13] = &wB60;
        desc.other_widgets[14] = &wC70;
        desc.other_widgets[15] = &wD80;
        desc.other_widgets[16] = &wE90;

        mp_screen_create_widgets(screen, &desc);
    }

    return screen;
}
