#include "common.h"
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
    s32 x44;
    s32 x48;
    f32 x4C;
    s32 x50;
    f32 x54;
    u32 x58;
    s32 x5C;
} ItemSlider;

typedef struct ItemTable {
    Item b;
    s32 *ids;
    s32 *vals;
    s32 n;
    s32 x4C;
    s32 x50;
    const char *x54;
    s32 x58;
    s32 x5C;
    s32 x60;
    s32 x64;
    s32 pad68[2];
} ItemTable;

typedef struct ItemText {
    Item b;
    s32 msg2;
    char text2[0xCC];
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

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(void *, u32, s32, char *);
extern void func_L00_0071AE38(void *, u32, s32, s32, s32, s32);
extern void func_L00_0071EE50(Menu *, Desc *);
extern s32 func_L00_00764E60(void);
extern const char *func_0045E850(s32 id);

char D_002216C0[8] = "";
extern u8 D_004BF8E0[];

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, (char *)text);
}

static inline void slider_init(ItemSlider *p, u32 id, s32 msg2, s32 x44)
{
    item_init(&p->b, id, 0, 0);
    p->b.type = 3;
    p->msg2 = msg2;
    p->x44 = x44;
    p->x48 = 0;
    p->x50 = 0;
    p->x4C = 1.0f;
    p->x54 = 1.0f;
    p->x58 = 0x70B6AB9E;
}

static inline void label_init(Item *p, u32 id, s32 msg, const char *text)
{
    item_init(p, id, msg, text);
    p->type = 0;
}

static inline void text_init(ItemText *p, u32 id, s32 msg, const char *text, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(&p->b, id, msg, (s32)text, msg2, (s32)text2);
}

static inline void table_init(ItemTable *p, s32 *ids, s32 *vals, s32 n, const char *x54)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 7;
    p->ids = ids;
    p->vals = vals;
    p->n = n;
    p->x54 = x54;
    p->x4C = 0;
    p->x50 = 0;
    p->x58 = 0;
    p->x5C = 0;
    p->x60 = -1;
    p->x64 = 0;
}

/* Constructor of the players page: builds its 24 items (sliders, a value table, labels and text
   rows) on the stack and passes their descriptor to the base page setup. Returns the page. */
Menu *func_L00_0075AE20(Menu *page)
{
    ItemSlider A;
    ItemText B;
    ItemSlider C;
    ItemText D;

    mp_screen_new(page);
    page->x240 = 0x4F000000;
    page->x23C = 4;
    page->x24C = (u8 *)page + 0x26C;
    page->x58 = D_004BF8E0;

    slider_init(&A, 0x35, 0x4F000034, func_L00_00764E60());
    text_init(&B, 0xFFFFFFFF, 0, 0, page->x240 | 0x5F, D_002216C0);
    slider_init(&C, 0x42, page->x240 | 0x42, 0x7571);
    text_init(&D, 0xFFFFFFFF, 0, 0, page->x240 | 0x5E, func_0045E850(0x10ED));
    {
        s32 ids[8] = {
            page->x240 | 0x5C, page->x240 | 0x5B, page->x240 | 0x5A, page->x240 | 0x59,
            page->x240 | 0x58, page->x240 | 0x57, page->x240 | 0x56, page->x240 | 0x55,
        };

        {
            s32 vals[8] = { 0x2F, 0x2E, 0x2D, 0x2C, 0x2B, 0x2A, 0x28, 0x27 };
            ItemTable E;
            Item F, G;
            ItemText H, I, J, K, M, N, O, P, Q, R, S, T, U, V, W, Y, Z;
            Desc d;
            Desc *dp;

            table_init(&E, ids, vals, 8, func_0045E850(0x3434));
            label_init(&F, 0x1B, page->x240 | 0x54, func_0045E850(0xFC1));
            label_init(&G, 0x17, page->x240 | 0x53, func_0045E850(0xFC2));
            text_init(&H, 0xFFFFFFFF, 0, 0, page->x240 | 0x5D, func_0045E850(0xF68));
            text_init(&I, 0x11, page->x240 | 0x50, func_0045E850(0xF8A), page->x240 | 0x46, 0);
            text_init(&J, 0x10, page->x240 | 0x4F, func_0045E850(0x10FC), page->x240 | 0x45, 0);
            text_init(&K, 0xF, page->x240 | 0x4E, func_0045E850(0x1322), page->x240 | 0x44, 0);
            text_init(&M, 0xE, page->x240 | 0x4D, func_0045E850(0x1101), page->x240 | 0x43, 0);
            text_init(&N, 0xD, page->x240 | 0x4C, func_0045E850(0x160B), page->x240 | 0x41, 0);
            text_init(&O, 0xC, page->x240 | 0x4B, func_0045E850(0x12A4), page->x240 | 0x40, 0);
            text_init(&P, 0xB, page->x240 | 0x4A, func_0045E850(0x1334), page->x240 | 0x3F, 0);
            text_init(&Q, 0xA, page->x240 | 0x49, func_0045E850(0x1335), page->x240 | 0x3E, 0);
            text_init(&R, 9, page->x240 | 0x48, func_0045E850(0x1336), page->x240 | 0x3D, 0);
            text_init(&S, 8, page->x240 | 0x47, func_0045E850(0x1337), page->x240 | 0x3C, 0);
            text_init(&T, 0xFFFFFFFF, 0, 0, 0, func_0045E850(0x133E));
            text_init(&U, 0xFFFFFFFF, 0, 0, page->x240 | 0x3B, D_002216C0);
            text_init(&V, 0xFFFFFFFF, 0, 0, page->x240 | 0x3A, func_0045E850(0x3124));
            text_init(&W, 0xFFFFFFFF, 0, 0, page->x240 | 0x39, D_002216C0);
            text_init(&Y, 0xFFFFFFFF, 0, 0, page->x240 | 0x38, func_0045E850(0x124));
            text_init(&Z, 0xFFFFFFFF, 0, 0, page->x240 | 0x37, func_0045E850(0xCD5));

            dp = &d;
            item_init(&dp->b, 0xFFFFFFFF, 0, 0);
            dp->x40 = -1;
            d.count = 0x18;
            d.items[0] = &A.b;
            d.items[1] = &B.b;
            d.items[2] = &C.b;
            d.items[3] = &D.b;
            d.items[4] = &E.b;
            d.items[5] = &F;
            d.items[6] = &G;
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
            d.items[17] = &S.b;
            d.items[18] = &T.b;
            d.items[19] = &U.b;
            d.items[20] = &V.b;
            d.items[21] = &W.b;
            d.items[22] = &Y.b;
            d.items[23] = &Z.b;
            func_L00_0071EE50(page, dp);
        }
    }
    return page;
}
