#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Item {
    s32 type;
    u32 id;
    s32 msg;
    char text[0x34];
} Item;

typedef struct ItemSlider {
    Item b;
    s32 msg2;
    s32 image_index;
    s32 x48;
    f32 x4C;
    s32 x50;
    f32 x54;
    s32 color;
    u8 pad5C[4];
} ItemSlider;

typedef struct ItemCycle {
    Item b;
    s32 *ids;
    s32 *vals;
    s32 count;
    s32 item_count;
    s32 items;
    const char *label;
    s32 cursor;
    s32 first_visible;
    s32 font_mode;
    s32 clip_width;
    u8 pad68[8];
} ItemCycle;

typedef struct ItemText {
    Item b;
    s32 msg2;
    char text2[0xC8];
} ItemText;

typedef struct Desc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} Desc;

typedef struct Menu {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x23C - 0x5C];
    s32 x23C;
    s32 widget_id_base;
    u8 pad244[0x24C - 0x244];
    void *widget_memory;
} Menu;

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(void *, u32, s32, char *);
extern void mp_text_row_desc_set(void *, u32, s32, s32, s32, s32);
extern void mp_screen_create_widgets(Menu *, Desc *);
extern s32 func_L00_00764E60(void);
extern const char *text_get(s32 id);
extern u8 mp_clan_leader_screen_vtable[];
extern char mp_clan_leader_empty_label[];

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, (char *)text);
}

static inline void slider_init(ItemSlider *p, u32 id, s32 msg, const char *text, s32 msg2, s32 x44, f32 scale, s32 x58)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->image_index = x44;
    p->b.type = 3;
    p->x48 = 0;
    p->x4C = scale;
    p->x50 = 0;
    p->x54 = scale;
    p->color = x58;
}

static inline void cycle_init(ItemCycle *p, s32 *ids, s32 *vals, s32 count, const char *label)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 7;
    p->ids = ids;
    p->vals = vals;
    p->count = count;
    p->item_count = 0;
    p->items = 0;
    p->label = label;
    p->cursor = 0;
    p->first_visible = 0;
    p->font_mode = -1;
    p->clip_width = 0;
}

static inline void label_init(ItemText *p, u32 id, s32 msg, const char *text, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(&p->b, id, msg, (s32)text, msg2, (s32)text2);
}

static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    label_init(p, 0xFFFFFFFF, 0, 0, msg2, text2);
}

static inline void button_init(Item *p, u32 id, s32 msg, const char *text)
{
    item_init(p, id, msg, text);
    p->type = 0;
}

char mp_clan_leader_empty_label[8] = {0};

/* Constructs the clan leader screen: sets its table and widget id base 0x3B000000, builds its 21
   menu items and installs them. */
Menu *mp_clan_leader_screen_init(Menu *screen)
{
    ItemSlider A;
    ItemText B, C, D;

    mp_screen_new(screen);
    screen->x23C = 6;
    screen->widget_id_base = 0x3B000000;
    screen->widget_memory = (u8 *)screen + 0x47C;
    screen->vtable = mp_clan_leader_screen_vtable;

    slider_init(&A, 0x38, 0, 0, screen->widget_id_base | 0x37, func_L00_00764E60(), 1.0f, 0x70B6AB9E);
    text_init(&B, screen->widget_id_base | 0x57, mp_clan_leader_empty_label);
    text_init(&C, screen->widget_id_base | 0x56, text_get(0xFC6));
    text_init(&D, screen->widget_id_base | 0x55, text_get(0xFC6));
    {
        s32 ids[6] = {
            screen->widget_id_base | 0x53, screen->widget_id_base | 0x51, screen->widget_id_base | 0x50,
            screen->widget_id_base | 0x4F, screen->widget_id_base | 0x4E, screen->widget_id_base | 0x4D
        };
        s32 vals[6] = { 0x31, 0x30, 0x2F, 0x2E, 0x2D, 0x2C };
        ItemCycle E;
        ItemText F, G, H, I, J;
        Item K, L, M, N, O, P;
        ItemText Q, R, S, T, U;
        Desc d;
        Desc *dp;

        cycle_init(&E, ids, vals, 6, text_get(0x101B));
        text_init(&F, screen->widget_id_base | 0x54, text_get(0x1654));
        label_init(&G, 9, screen->widget_id_base | 0x4C, text_get(0x1101), screen->widget_id_base | 0x48, 0);
        label_init(&H, 8, screen->widget_id_base | 0x4B, text_get(0x1334), screen->widget_id_base | 0x47, 0);
        label_init(&I, 7, screen->widget_id_base | 0x4A, text_get(0x1336), screen->widget_id_base | 0x46, 0);
        label_init(&J, 6, screen->widget_id_base | 0x49, text_get(0x3116), screen->widget_id_base | 0x45, 0);
        button_init(&K, 0x1F, screen->widget_id_base | 0x44, text_get(0x1171));
        button_init(&L, 0x1B, screen->widget_id_base | 0x43, text_get(0x341A));
        button_init(&M, 0x17, screen->widget_id_base | 0x42, text_get(0xFCE));
        button_init(&N, 0x13, screen->widget_id_base | 0x41, text_get(0x168F));
        button_init(&O, 0xF, screen->widget_id_base | 0x40, text_get(0xFC9));
        button_init(&P, 0xB, screen->widget_id_base | 0x3F, text_get(0xFD2));
        text_init(&Q, screen->widget_id_base | 0x3E, text_get(0x3119));
        text_init(&R, screen->widget_id_base | 0x3D, mp_clan_leader_empty_label);
        text_init(&S, screen->widget_id_base | 0x3C, text_get(0x3780));
        text_init(&T, screen->widget_id_base | 0x3B, text_get(0x124));
        text_init(&U, screen->widget_id_base | 0x3A, text_get(0xCD5));

        dp = &d;
        item_init(&dp->b, 0xFFFFFFFF, 0, 0);
        dp->x40 = -1;
        d.count = 0x15;
        d.items[0] = &A.b;
        d.items[1] = &B.b;
        d.items[2] = &D.b;
        d.items[3] = &E.b;
        d.items[4] = &C.b;
        d.items[5] = &F.b;
        d.items[6] = &G.b;
        d.items[7] = &H.b;
        d.items[8] = &I.b;
        d.items[9] = &J.b;
        d.items[10] = &K;
        d.items[11] = &L;
        d.items[12] = &M;
        d.items[13] = &N;
        d.items[14] = &O;
        d.items[15] = &P;
        d.items[16] = &Q.b;
        d.items[17] = &R.b;
        d.items[18] = &S.b;
        d.items[19] = &T.b;
        d.items[20] = &U.b;
        mp_screen_create_widgets(screen, dp);
    }
    return screen;
}
