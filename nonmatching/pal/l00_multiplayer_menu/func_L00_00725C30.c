/* Not matched: PAL SCES_532.85.
 * BYTES 14/916 (9 words differ).
 * Code, frame and stack layout agree; only two callee-saved registers swap: retail keeps &D
 * (sp+0x1B0) in $fp and &E (sp+0x210) in $s7, this version the reverse (allocator tie).
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00725C30 nonmatching/pal/l00_multiplayer_menu/func_L00_00725C30.c --diff
 */
#include "common.h"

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
    s32 x58;
} ItemSlider;

typedef struct ItemPick {
    Item b;
    s32 msg2;
    s32 count;
    s32 *msgs;
    s32 x4C;
    const char *x50;
} ItemPick;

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

extern void *func_L00_0071AEF0(void *);
extern void func_L00_0071ADF0(Item *, u32, s32, char *);
extern void func_L00_0071AE38(void *, u32, s32, s32, s32, s32);
extern void func_L00_0071EE50(Menu *, Desc *);
extern s32 func_L00_00764E60(void);
extern const char *func_0045E850(s32 id);
extern u8 D_004BAD90[];
char D_00220F38[] = "";

static inline void item_init(Item *it, u32 id, s32 msg, char *text)
{
    it->type = -1;
    func_L00_0071ADF0(it, id, msg, text);
}

static inline void slider_init(ItemSlider *p, u32 id, s32 msg, char *text, s32 msg2, s32 x44, s32 x48, f32 x4C, s32 x50, f32 x54, s32 x58)
{
    item_init(&p->b, id, msg, text);
    p->b.type = 3;
    p->msg2 = msg2;
    p->x44 = x44;
    p->x48 = x48;
    p->x4C = x4C;
    p->x50 = x50;
    p->x54 = x54;
    p->x58 = x58;
}

static inline void pick_init(ItemPick *p, s32 msg2, s32 count, s32 *msgs, const char *x50)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 0xC;
    p->msg2 = msg2;
    p->count = count;
    p->msgs = msgs;
    p->x4C = 0;
    p->x50 = x50;
}

static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(&p->b, 0xFFFFFFFF, 0, 0, msg2, (s32)text2);
}

#define X(k) (self->x240 | (k))
#define L(k) func_0045E850(k)

Menu *func_L00_00725C30(Menu *self)
{
    ItemSlider A;
    ItemText B;

    func_L00_0071AEF0(self);
    self->x58 = D_004BAD90;
    self->x23C = 3;
    self->x240 = 0x39000000;
    self->x24C = (u8 *)self + 0x278;

    slider_init(&A, 0x13, 0, 0, X(0x12), func_L00_00764E60(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    text_init(&B, X(0x20), D_00220F38);
    {
        s32 msgs[7] = { X(0x1F), X(0x1E), X(0x1D), X(0x1C), X(0x1B), X(0x1A), X(0x19) };
        ItemPick D;
        ItemText E, F, G, H;
        Desc d;
        Desc *dp;

        pick_init(&D, X(6), 7, msgs, L(0x1010));
        text_init(&E, X(0x18), L(0xFCE));
        text_init(&F, X(0x17), D_00220F38);
        text_init(&G, X(0x16), D_00220F38);
        text_init(&H, X(0x15), L(0xCD5));

        dp = &d;
        item_init(&dp->b, 0xFFFFFFFF, 0, 0);
        dp->x40 = -1;
        d.count = 7;
        d.items[0] = &A.b;
        d.items[1] = &B.b;
        d.items[2] = &D.b;
        d.items[3] = &E.b;
        d.items[4] = &F.b;
        d.items[5] = &G.b;
        d.items[6] = &H.b;
        func_L00_0071EE50(self, dp);
    }
    return self;
}
