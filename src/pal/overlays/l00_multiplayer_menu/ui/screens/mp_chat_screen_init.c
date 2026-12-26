#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Head {
    s32 type;
    s32 element_id;
    s32 f8;
    char name[0x34];
} Head;

typedef struct Slider {
    Head base;
    s32 element_id;
    s32 f44;
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    u32 color;
    s32 f5C;
} Slider;

typedef struct TextItem {
    Head base;
    s32 element_id;
    char f44[0xCC];
} TextItem;

typedef struct Choice {
    Head base;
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
    s32 f68;
    s32 f6C;
} Choice;

typedef struct Toggle {
    Head base;
    s32 element_id;
    s32 f44;
    u8 f48;
    char f49[7];
} Toggle;

typedef struct List {
    Head base;
    s32 f40;
    s32 widget_count;
    void *widgets[98];
} List;

typedef struct Screen {
    char _p0[0x58];
    void *vtable;
    char _p5C[0x238 - 0x5C];
    u32 hint;
    s32 f23C;
    s32 widget_id_base;
    char _p244[0x24C - 0x244];
    void *widget_memory;
} Screen;

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(void *, u32, s32, char *);
extern void mp_text_row_desc_set(void *, u32, s32, s32, s32, s32);
extern void mp_screen_create_widgets(void *, List *);
extern s32 func_L00_00764E60(void);
extern const char *text_get(s32 id);
extern u8 mp_chat_screen_vtable[];
/* Empty string read through $gp. */
char multiplayer_screen_empty_text[8] = "";

static inline void init_slider(Slider *s, u32 id, s32 label, s32 count, f32 scale, u32 color) {
    s->base.type = -1;
    mp_widget_desc_set(s, id, 0, 0);
    s->base.type = 3;
    s->element_id = label;
    s->f44 = count;
    s->f48 = 0;
    s->f4C = scale;
    s->f50 = 0;
    s->f54 = scale;
    s->color = color;
}

static inline void init_text(TextItem *t, u32 id, s32 label, const char *text) {
    t->base.type = -1;
    mp_widget_desc_set(t, 0xFFFFFFFFU, 0, 0);
    mp_text_row_desc_set(t, id, 0, 0, label, (s32)text);
}

static inline void init_choice(Choice *c, s32 *ids, s32 *values, s32 count, const char *text, s32 mode) {
    c->base.type = -1;
    mp_widget_desc_set(c, 0xFFFFFFFFU, 0, 0);
    c->base.type = 7;
    c->row_elements = ids;
    c->row_value_elements = values;
    c->row_count = count;
    c->item_count = 0;
    c->items = 0;
    c->title = text;
    c->cursor = 0;
    c->first_visible = 0;
    c->font_mode = mode;
    c->clip_width = 0;
}

static inline void init_list(List *l) {
    l->base.type = -1;
    mp_widget_desc_set(l, 0xFFFFFFFFU, 0, 0);
    l->f40 = -1;
}

/* Constructs the chat screen: sets its table and widget id base 0x55000000, builds its 14 menu
   items and installs them. */
Screen *mp_chat_screen_init(Screen *screen) {
    Slider slider;
    TextItem item0;
    TextItem item1;
    TextItem item2;
    TextItem item3;
    TextItem item4;

    mp_screen_new(screen);
    screen->vtable = mp_chat_screen_vtable;
    screen->hint = 0xFFFFFFFF;
    screen->widget_id_base = 0x55000000;
    screen->f23C = 0xA;
    screen->widget_memory = (u8 *)screen + 0x2884;

    init_slider(&slider, 0x28, screen->widget_id_base | 0x27, func_L00_00764E60(), 1.0f, 0x70B6AB9E);
    init_text(&item0, 0xFFFFFFFFU, screen->widget_id_base | 0x54, multiplayer_screen_empty_text);
    init_text(&item1, 0xFFFFFFFFU, screen->widget_id_base | 0x53, 0);
    init_text(&item2, 0xFFFFFFFFU, screen->widget_id_base | 0x51, text_get(0x3108));
    init_text(&item3, 0xFFFFFFFFU, screen->widget_id_base | 0x50, text_get(0x1005));
    init_text(&item4, 0xFFFFFFFFU, screen->widget_id_base | 0x4F, 0);
    {
        s32 ids0[10] = { screen->widget_id_base | 0x4E, screen->widget_id_base | 0x4D, screen->widget_id_base | 0x4C, screen->widget_id_base | 0x4B,
                         screen->widget_id_base | 0x4A, screen->widget_id_base | 0x49, screen->widget_id_base | 0x48, screen->widget_id_base | 0x47,
                         screen->widget_id_base | 0x46, screen->widget_id_base | 0x45 };
        Choice choice0;

        init_choice(&choice0, ids0, 0, 10, 0, 2);
        {
            s32 ids1[10] = { screen->widget_id_base | 0x44, screen->widget_id_base | 0x43, screen->widget_id_base | 0x42, screen->widget_id_base | 0x41,
                             screen->widget_id_base | 0x40, screen->widget_id_base | 0x3F, screen->widget_id_base | 0x3E, screen->widget_id_base | 0x3D,
                             screen->widget_id_base | 0x3C, screen->widget_id_base | 0x3B };
            Choice choice1;

            init_choice(&choice1, ids1, 0, 10, 0, 2);
            {
                s32 ids2[10] = { screen->widget_id_base | 0x3A, screen->widget_id_base | 0x39, screen->widget_id_base | 0x38, screen->widget_id_base | 0x37,
                                 screen->widget_id_base | 0x36, screen->widget_id_base | 0x35, screen->widget_id_base | 0x34, screen->widget_id_base | 0x33,
                                 screen->widget_id_base | 0x32, screen->widget_id_base | 0x31 };
                s32 values2[10] = { 0x16, 0x15, 0x14, 0x13, 0x12, 0x11, 0x10, 0xF, 0xE, 0xD };
                Choice choice2;
                TextItem item5;
                Head separator;
                TextItem item6;
                TextItem item7;
                TextItem item8;
                List list;

                init_choice(&choice2, ids2, values2, 10, 0, 2);
                init_text(&item5, 4, screen->widget_id_base | 0x30, multiplayer_screen_empty_text);
                separator.type = -1;
                mp_widget_desc_set(&separator, 0xFFFFFFFFU, 0, 0);
                separator.type = 0;
                init_text(&item6, 0xFFFFFFFFU, screen->widget_id_base | 0x2F, text_get(0x23DD));
                init_text(&item7, 0xFFFFFFFFU, screen->widget_id_base | 0x2C, text_get(0x124));
                init_text(&item8, 0xFFFFFFFFU, screen->widget_id_base | 0x2B, text_get(0xCD5));
                init_list(&list);
                list.widget_count = 14;
                list.widgets[0] = &item0;
                list.widgets[1] = &slider;
                list.widgets[2] = &item1;
                list.widgets[3] = &item2;
                list.widgets[4] = &item3;
                list.widgets[5] = &item4;
                list.widgets[6] = &choice0;
                list.widgets[7] = &choice1;
                list.widgets[8] = &choice2;
                list.widgets[9] = &item5;
                list.widgets[10] = &separator;
                list.widgets[11] = &item6;
                list.widgets[12] = &item7;
                list.widgets[13] = &item8;
                mp_screen_create_widgets(screen, &list);
            }
        }
    }
    return screen;
}
