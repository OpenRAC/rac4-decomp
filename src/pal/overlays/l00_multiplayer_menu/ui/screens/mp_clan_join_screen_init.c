#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} Ids;

typedef struct {
    s32 type;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 element_id;
    s32 image_index;
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    s32 color;
} Rec0;

typedef struct {
    s32 type;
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
    s32 type;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 widget_count;
    void *widgets[98];
} Lists;

typedef struct {
    char pad0[0x58];
    void *vtable;
    char pad5C[0x23C - 0x5C];
    s32 f23C;
    s32 widget_id_base;
    char pad244[0x24C - 0x244];
    void *widget_memory;
} MpScreen;

extern s32 text_get(s32);
extern void mp_widget_desc_set_pal(void *, u32, s32, void *);
extern void mp_text_row_desc_set_pal(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, void *text_b);
extern void *mp_screen_new_pal(void *);
extern void mp_screen_create_widgets(void *, void *);
extern s32 func_L00_00769E70(void);
extern u8 mp_clan_join_screen_vtable[];

static inline void init_header(Rec0 *p, u32 id, s32 a, s32 b, s32 c, f32 d, s32 e, f32 f, s32 g) {
    p->type = -1;
    mp_widget_desc_set_pal(p, id, 0, 0);
    p->type = 3;
    p->element_id = a;
    p->image_index = b;
    p->f48 = c;
    p->f50 = e;
    p->f4C = d;
    p->f54 = f;
    p->color = g;
}

static inline void init_rec(Rec *p, s32 a, void *b) {
    p->type = -1;
    mp_widget_desc_set_pal(p, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set_pal(p, 0xFFFFFFFF, 0, 0, a, b);
}

typedef struct {
    s32 type;
    char pad4[0x3C];
    Ids *row_elements;
    Ids *row_value_elements;
    s32 row_count;
    s32 item_count;
    s32 items;
    s32 title;
    s32 cursor;
    s32 first_visible;
    s32 font_mode;
    s32 clip_width;
    s32 f68[2];
} RecList;

static inline void init_list(RecList *p, Ids *a, Ids *b, s32 n, s32 str) {
    p->type = -1;
    mp_widget_desc_set_pal(p, 0xFFFFFFFF, 0, 0);
    p->type = 7;
    p->row_elements = a;
    p->row_value_elements = b;
    p->row_count = n;
    p->item_count = 0;
    p->items = 0;
    p->title = str;
    p->cursor = 0;
    p->first_visible = 0;
    p->font_mode = -1;
    p->clip_width = 0;
}

typedef struct {
    u8 pad00[0xBD];
    u8 language;
} Options;

extern Options game_settings;

/* Sets up the menu screen: nine records (a header, two labels, a list of two id tables and five more labels) and the table that holds them. */
void *mp_clan_join_screen_init(MpScreen *screen) {
    Rec0 header;
    Rec title;
    Rec label;
    Ids ids;
    mp_screen_new_pal(screen);
    screen->widget_id_base = 0x3A000000;
    screen->f23C = 9;
    screen->widget_memory = (u8 *)screen + 0x380;
    screen->vtable = mp_clan_join_screen_vtable;
    init_header(&header, 0x1B, 0x3A00001A, func_L00_00769E70(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    init_rec(&title, screen->widget_id_base | 0x2C, "");
    init_rec(&label, screen->widget_id_base | 0x2B, (void *)text_get(0xFC8));
    ids = (Ids){
        screen->widget_id_base | 0x2A, screen->widget_id_base | 0x28, screen->widget_id_base | 0x27, screen->widget_id_base | 0x26,
        screen->widget_id_base | 0x25, screen->widget_id_base | 0x24, screen->widget_id_base | 0x23, screen->widget_id_base | 0x22,
    };
    {
        Ids other_ids = (Ids){
            screen->widget_id_base | 0x15, screen->widget_id_base | 0x14, screen->widget_id_base | 0x13, screen->widget_id_base | 0x12,
            screen->widget_id_base | 0x11, screen->widget_id_base | 0x10, screen->widget_id_base | 0xF, screen->widget_id_base | 0xE,
        };
        RecList list;
        Rec label2;
        Rec label3;
        Rec label4;
        Rec label5;
        Rec label6;
        Lists lists;
        Lists *lp;

        init_list(&list, &ids, &other_ids, 8, text_get(0x101D));
        init_rec(&label2, screen->widget_id_base | 0x21, (void *)text_get(0xFC8));
        init_rec(&label3, screen->widget_id_base | 0x20, (void *)text_get(0x3527));
        init_rec(&label4, screen->widget_id_base | 0x1F, (void *)text_get(0xFCB));
        init_rec(&label5, screen->widget_id_base | 0x1E, (void *)text_get(0x23C6));
        init_rec(&label6, screen->widget_id_base | 0x1D, (void *)(game_settings.language == 5 ? text_get(0x177) : text_get(0xCD5)));
        lp = &lists;
        lists.type = -1;
        mp_widget_desc_set_pal(lp, 0xFFFFFFFF, 0, 0);
        lp->f40 = -1;
        lists.widget_count = 9;
        lists.widgets[0] = &header;
        lists.widgets[1] = &title;
        lists.widgets[2] = &label;
        lists.widgets[3] = &list;
        lists.widgets[4] = &label2;
        lists.widgets[5] = &label3;
        lists.widgets[6] = &label4;
        lists.widgets[7] = &label5;
        lists.widgets[8] = &label6;
        mp_screen_create_widgets(screen, lp);
    }
    return screen;
}
