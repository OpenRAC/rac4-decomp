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

typedef struct ItemSep {
    Item b;
    s32 msg2;
    s32 x44;
    u8 x48;
} ItemSep;

typedef struct ItemSlider {
    Item b;
    s32 msg2;
    s32 x44;
    s32 x48;
    f32 x4C;
    s32 x50;
    f32 x54;
    u32 x58;
} ItemSlider;

typedef struct ItemText {
    Item b;
    s32 msg2;
    char text2[0xC8];
} ItemText;

typedef struct WidgetListDesc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} WidgetListDesc;

typedef struct MpPlayerDetails {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x23C - 0x5C];
    s32 x23C;
    s32 element_id_base;
    u8 pad244[0x24C - 0x244];
    void *x24C;
} MpPlayerDetails;

extern void *mp_screen_new_pal(MpPlayerDetails *);
extern void mp_widget_desc_set_pal(Item *, u32, s32, const char *);
extern void mp_text_row_desc_set_pal(Item *, u32, s32, const char *, s32, const char *);
extern void mp_screen_create_widgets(MpPlayerDetails *, WidgetListDesc *);
extern const char *text_get(s32 id);
extern s32 func_L00_00764E60(void);
extern u8 mp_player_details_vtable[];
extern u8 *mp_player_details_empty_label[];

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    mp_widget_desc_set_pal(it, id, msg, text);
}

static inline void label_init(Item *it, u32 id, s32 msg, const char *text)
{
    item_init(it, id, msg, text);
    it->type = 0;
}

static inline void sep_init(ItemSep *p, s32 msg2, s32 x44)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->msg2 = msg2;
    p->b.type = 4;
    p->x44 = x44;
    p->x48 = 0;
}

static inline void slider_init(ItemSlider *p, u32 id, s32 msg2, s32 x44)
{
    item_init(&p->b, id, 0, 0);
    p->msg2 = msg2;
    p->b.type = 3;
    p->x44 = x44;
    p->x48 = 0;
    p->x50 = 0;
    p->x4C = 1.0f;
    p->x54 = 1.0f;
    p->x58 = 0x70B6AB9E;
}

static inline void text_init(ItemText *p, s32 msg, const char *text, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set_pal(&p->b, 0xFFFFFFFF, msg, text, msg2, text2);
}

static inline void desc_init(WidgetListDesc *p)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->x40 = -1;
}

/* Constructs the player details screen: sets its vtable and element id base and builds its 30
   items (name, rank icon, statistic fields and buttons). */
MpPlayerDetails *mp_player_details_construct(MpPlayerDetails *screen)
{
    ItemSep A;
    ItemSlider B;
    ItemText C;
    ItemSlider D;
    ItemText E, F, G, H, I, J, K, M, N, O, P, Q, R;
    Item S, T, U, V, W, Y, Z, AA, AB;
    ItemText AC, AD, AE, AF;
    WidgetListDesc d;

    mp_screen_new_pal(screen);
    screen->vtable = mp_player_details_vtable;
    screen->x23C = 0x1B;
    screen->element_id_base = 0x4C000000;
    screen->x24C = (u8 *)screen + 0x298;

    sep_init(&A, 0, 0x39);
    slider_init(&B, 0x17, screen->element_id_base | 0x16, func_L00_00764E60());
    text_init(&C, 0, 0, screen->element_id_base | 0x35, (const char *)mp_player_details_empty_label);
    slider_init(&D, 0x25, screen->element_id_base | 0x25, 0x7571);
    text_init(&E, 0, 0, screen->element_id_base | 0x34, 0);
    text_init(&F, screen->element_id_base | 0x33, text_get(0xF8A), screen->element_id_base | 0x2A, 0);
    text_init(&G, screen->element_id_base | 0x32, text_get(0x10FC), screen->element_id_base | 0x28, 0);
    text_init(&H, screen->element_id_base | 0x31, text_get(0xFC8), screen->element_id_base | 0x27, 0);
    text_init(&I, screen->element_id_base | 0x30, text_get(0x1101), screen->element_id_base | 0x26, 0);
    text_init(&J, screen->element_id_base | 0x2F, text_get(0x160B), screen->element_id_base | 0x24, 0);
    text_init(&K, screen->element_id_base | 0x2E, text_get(0x12A4), screen->element_id_base | 0x23, 0);
    text_init(&M, screen->element_id_base | 0x2D, text_get(0x1334), screen->element_id_base | 0x22, 0);
    text_init(&N, screen->element_id_base | 0x2C, text_get(0x1335), screen->element_id_base | 0x21, 0);
    text_init(&O, screen->element_id_base | 0x2B, text_get(0x1336), screen->element_id_base | 0x20, 0);
    text_init(&P, 0, text_get(0x1337), 0, 0);
    text_init(&Q, 0, text_get(0x133E), 0, 0);
    text_init(&R, 0, text_get(0xF67), 0, 0);
    label_init(&S, 0xFFFFFFFF, 0, text_get(0x15D7));
    label_init(&T, 5, screen->element_id_base | 0x1D, text_get(0xF8D));
    label_init(&U, 0xD, screen->element_id_base | 0x1F, text_get(0x15CD));
    label_init(&V, 0xD, screen->element_id_base | 0x1F, text_get(0xF8F));
    label_init(&W, 9, screen->element_id_base | 0x1E, text_get(0xF90));
    label_init(&Y, 9, screen->element_id_base | 0x1E, text_get(0xF91));
    label_init(&Z, 5, screen->element_id_base | 0x1D, text_get(0xF92));
    label_init(&AA, 5, screen->element_id_base | 0x1D, text_get(0xF93));
    label_init(&AB, 5, screen->element_id_base | 0x1D, text_get(0xF94));
    text_init(&AC, 0, 0, screen->element_id_base | 0x1C, text_get(0xF88));
    text_init(&AD, 0, 0, screen->element_id_base | 0x1B, text_get(0x160E));
    text_init(&AE, 0, 0, screen->element_id_base | 0x1A, text_get(0x124));
    text_init(&AF, 0, 0, screen->element_id_base | 0x19, text_get(0xCD5));

    desc_init(&d);
    d.count = 0x1E;
    d.items[0] = &A.b;
    d.items[2] = &B.b;
    d.items[1] = &C.b;
    d.items[3] = &D.b;
    d.items[4] = &E.b;
    d.items[5] = &F.b;
    d.items[6] = &G.b;
    d.items[7] = &H.b;
    d.items[8] = &I.b;
    d.items[9] = &J.b;
    d.items[10] = &K.b;
    d.items[11] = &M.b;
    d.items[12] = &N.b;
    d.items[13] = &O.b;
    d.items[14] = &P.b;
    d.items[15] = &Q.b;
    d.items[16] = &R.b;
    d.items[17] = &S;
    d.items[18] = &T;
    d.items[19] = &U;
    d.items[20] = &V;
    d.items[21] = &W;
    d.items[22] = &Y;
    d.items[23] = &Z;
    d.items[24] = &AA;
    d.items[25] = &AB;
    d.items[26] = &AC.b;
    d.items[27] = &AD.b;
    d.items[28] = &AE.b;
    d.items[29] = &AF.b;
    mp_screen_create_widgets(screen, &d);
    return screen;
}
