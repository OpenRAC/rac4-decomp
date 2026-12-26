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
    char _p5C[0x23C - 0x5C];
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
extern u8 mp_clan_invite_screen_vtable[];
extern char mp_clan_invite_blank_text[];

static inline void init_slider(Slider *s, u32 id, s32 label, s32 count, f32 scale, u32 color) {
    s->base.type = -1;
    mp_widget_desc_set(s, id, 0, 0);
    s->base.type = 3;
    s->f44 = count;
    s->element_id = label;
    s->f48 = 0;
    s->f4C = scale;
    s->f50 = 0;
    s->f54 = scale;
    s->color = color;
}

static inline void init_text(TextItem *t, s32 label, const char *text) {
    t->base.type = -1;
    mp_widget_desc_set(t, 0xFFFFFFFFU, 0, 0);
    mp_text_row_desc_set(t, 0xFFFFFFFFU, 0, 0, label, (s32)text);
}

static inline void init_choice(Choice *c, s32 *ids, s32 *values, s32 count, const char *text) {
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
    c->font_mode = -1;
    c->clip_width = 0;
}

static inline void init_toggle(Toggle *t, s32 label, s32 text_id) {
    t->base.type = -1;
    mp_widget_desc_set(t, 0xFFFFFFFFU, 0, 0);
    t->base.type = 4;
    t->element_id = label;
    t->f44 = text_id;
    t->f48 = 0;
}

/* Constructs the clan invitation screen: sets its table and widget id base 0x3C000000, builds
   its 12 menu items and installs them. */
Screen *mp_clan_invite_screen_init(Screen *screen) {
    Slider slider;
    TextItem item0;
    TextItem item1;
    TextItem item2;

    mp_screen_new(screen);
    screen->vtable = mp_clan_invite_screen_vtable;
    screen->f23C = 7;
    screen->widget_id_base = 0x3C000000;
    screen->widget_memory = (u8 *)screen + 0x474;

    init_slider(&slider, 0x2D, screen->widget_id_base | 0x2C, func_L00_00764E60(), 1.0f, 0x70B6AB9E);
    init_text(&item0, screen->widget_id_base | 0x46, mp_clan_invite_blank_text);
    init_text(&item1, screen->widget_id_base | 0x45, text_get(0xFC9));
    init_text(&item2, screen->widget_id_base | 0x44, text_get(0x2402));
    {
        s32 ids0[8] = { screen->widget_id_base | 0x43, screen->widget_id_base | 0x42, screen->widget_id_base | 0x41, screen->widget_id_base | 0x40,
                        screen->widget_id_base | 0x3F, screen->widget_id_base | 0x3E, screen->widget_id_base | 0x3D, screen->widget_id_base | 0x3C };
        s32 values0[8] = { 0x26, 0x25, 0x24, 0x23, 0x22, 0x21, 0x20, 0x1F };
        Choice choice0;

        init_choice(&choice0, ids0, values0, 8, text_get(0x101D));
        {
            s32 ids1[8] = { screen->widget_id_base | 0x3B, screen->widget_id_base | 0x3A, screen->widget_id_base | 0x39, screen->widget_id_base | 0x38,
                            screen->widget_id_base | 0x37, screen->widget_id_base | 0x36, screen->widget_id_base | 0x35, screen->widget_id_base | 0x34 };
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

            init_choice(&choice1, ids1, values1, 8, text_get(0x101A));
            init_toggle(&toggle, screen->widget_id_base | 3, 0x23);
            init_text(&item3, screen->widget_id_base | 0x33, text_get(0xFC9));
            init_text(&item4, screen->widget_id_base | 0x32, text_get(0x23C5));
            init_text(&item5, screen->widget_id_base | 0x31, text_get(0x23BF));
            init_text(&item6, screen->widget_id_base | 0x30, text_get(0x124));
            init_text(&item7, screen->widget_id_base | 0x2F, text_get(0xCD5));
            l = &list;
            l->base.type = -1;
            mp_widget_desc_set(l, 0xFFFFFFFFU, 0, 0);
            l->f40 = -1;
            list.widget_count = 12;
            list.widgets[0] = &slider;
            list.widgets[1] = &item0;
            list.widgets[2] = &item1;
            list.widgets[3] = &item2;
            list.widgets[4] = &choice0;
            list.widgets[5] = &choice1;
            list.widgets[6] = &toggle;
            list.widgets[7] = &item3;
            list.widgets[8] = &item4;
            list.widgets[9] = &item5;
            list.widgets[10] = &item6;
            list.widgets[11] = &item7;
            mp_screen_create_widgets(screen, l);
        }
    }
    return screen;
}
