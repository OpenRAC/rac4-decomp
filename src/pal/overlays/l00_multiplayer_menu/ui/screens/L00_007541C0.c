#include "common.h"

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

typedef struct Desc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} Desc;

typedef struct Menu {
    u8 pad0[0x58];
    void *x58;
    u8 pad5C[0x23C - 0x5C];
    s32 x23C;
    s32 x240;
    u8 pad244[0x24C - 0x244];
    void *x24C;
} Menu;

extern void *func_L00_0071ED58(Menu *);
extern void func_L00_0071EC58(Item *, u32, s32, const char *);
extern void func_L00_0071ECA0(Item *, u32, s32, const char *, s32, const char *);
extern void func_L00_0071EE50(Menu *, Desc *);
extern const char *func_0045E850(s32 id);
extern s32 func_L00_00764E60(void);
extern u8 D_004BF108[];
extern u8 *D_00221430[];

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    func_L00_0071EC58(it, id, msg, text);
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
    func_L00_0071ECA0(&p->b, 0xFFFFFFFF, msg, text, msg2, text2);
}

static inline void desc_init(Desc *p)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->x40 = -1;
}

/* Constructs the player details screen: sets its vtable and element id base and builds its 30
   items (name, rank icon, statistic fields and buttons). */
Menu *func_L00_007541C0(Menu *screen)
{
    ItemSep A;
    ItemSlider B;
    ItemText C;
    ItemSlider D;
    ItemText E, F, G, H, I, J, K, M, N, O, P, Q, R;
    Item S, T, U, V, W, Y, Z, AA, AB;
    ItemText AC, AD, AE, AF;
    Desc d;

    func_L00_0071ED58(screen);
    screen->x58 = D_004BF108;
    screen->x23C = 0x1B;
    screen->x240 = 0x4C000000;
    screen->x24C = (u8 *)screen + 0x298;

    sep_init(&A, 0, 0x39);
    slider_init(&B, 0x17, screen->x240 | 0x16, func_L00_00764E60());
    text_init(&C, 0, 0, screen->x240 | 0x35, (const char *)D_00221430);
    slider_init(&D, 0x25, screen->x240 | 0x25, 0x7571);
    text_init(&E, 0, 0, screen->x240 | 0x34, 0);
    text_init(&F, screen->x240 | 0x33, func_0045E850(0xF8A), screen->x240 | 0x2A, 0);
    text_init(&G, screen->x240 | 0x32, func_0045E850(0x10FC), screen->x240 | 0x28, 0);
    text_init(&H, screen->x240 | 0x31, func_0045E850(0xFC8), screen->x240 | 0x27, 0);
    text_init(&I, screen->x240 | 0x30, func_0045E850(0x1101), screen->x240 | 0x26, 0);
    text_init(&J, screen->x240 | 0x2F, func_0045E850(0x160B), screen->x240 | 0x24, 0);
    text_init(&K, screen->x240 | 0x2E, func_0045E850(0x12A4), screen->x240 | 0x23, 0);
    text_init(&M, screen->x240 | 0x2D, func_0045E850(0x1334), screen->x240 | 0x22, 0);
    text_init(&N, screen->x240 | 0x2C, func_0045E850(0x1335), screen->x240 | 0x21, 0);
    text_init(&O, screen->x240 | 0x2B, func_0045E850(0x1336), screen->x240 | 0x20, 0);
    text_init(&P, 0, func_0045E850(0x1337), 0, 0);
    text_init(&Q, 0, func_0045E850(0x133E), 0, 0);
    text_init(&R, 0, func_0045E850(0xF67), 0, 0);
    label_init(&S, 0xFFFFFFFF, 0, func_0045E850(0x15D7));
    label_init(&T, 5, screen->x240 | 0x1D, func_0045E850(0xF8D));
    label_init(&U, 0xD, screen->x240 | 0x1F, func_0045E850(0x15CD));
    label_init(&V, 0xD, screen->x240 | 0x1F, func_0045E850(0xF8F));
    label_init(&W, 9, screen->x240 | 0x1E, func_0045E850(0xF90));
    label_init(&Y, 9, screen->x240 | 0x1E, func_0045E850(0xF91));
    label_init(&Z, 5, screen->x240 | 0x1D, func_0045E850(0xF92));
    label_init(&AA, 5, screen->x240 | 0x1D, func_0045E850(0xF93));
    label_init(&AB, 5, screen->x240 | 0x1D, func_0045E850(0xF94));
    text_init(&AC, 0, 0, screen->x240 | 0x1C, func_0045E850(0xF88));
    text_init(&AD, 0, 0, screen->x240 | 0x1B, func_0045E850(0x160E));
    text_init(&AE, 0, 0, screen->x240 | 0x1A, func_0045E850(0x124));
    text_init(&AF, 0, 0, screen->x240 | 0x19, func_0045E850(0xCD5));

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
    func_L00_0071EE50(screen, &d);
    return screen;
}
