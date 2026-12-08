/* Not matched: PAL SCES_532.85.
 * BYTES 24/2164 (20 words differ).
 * Every instruction and the stack layout match; only the saved registers holding the pointers of items 17..21
 * differ (retail s4,fp,s7,s6,s5; ours fp,s7,s6,s5,s4), an allocator priority tie.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0074B380 nonmatching/pal/l00_multiplayer_menu/func_L00_0074B380.c --diff
 */
#include "common.h"

typedef struct Item {
    s32 type;
    u32 id;
    s32 msg;
    char text[0x34];
} Item;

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
    u8 pad5C[0x238 - 0x5C];
    u32 x238;
    s32 x23C;
    s32 x240;
    u8 pad244[0x24C - 0x244];
    void *x24C;
} Menu;

extern void *func_L00_0071AEF0(void *);
extern void func_L00_0071ADF0(Item *, u32, s32, const char *);
extern void func_L00_0071AE38(Item *, u32, s32, const char *, s32, const char *);
extern void func_L00_0071EE50(Menu *, Desc *);
extern const char *func_0045E850(s32 id);
extern u8 D_004BE190[];
char D_L00_00221350[] = "";

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    func_L00_0071ADF0(it, id, msg, text);
}

static inline void text_init(ItemText *p, s32 msg, const char *text, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(&p->b, 0xFFFFFFFF, msg, text, msg2, text2);
}

#define X(k) (self->x240 | (k))
#define L(k) func_0045E850(k)

Menu *func_L00_0074B380(Menu *self)
{
    ItemText A, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W;
    Desc d;
    Desc *dp;

    func_L00_0071AEF0(self);
    self->x58 = D_004BE190;
    self->x238 = 0xFFFFFFFF;
    self->x240 = 0x52000000;
    self->x23C = 0x17;
    self->x24C = (u8 *)self + 0x29C;

    text_init(&A, 0, 0, X(0x28), D_L00_00221350);
    text_init(&B, 0, 0, X(0x27), D_L00_00221350);
    text_init(&C, 0, 0, X(0x16), L(0x2418));
    text_init(&D, 0, 0, X(0x15), L(0x3018));
    text_init(&E, 0, 0, X(0x14), L(0x3019));
    text_init(&F, 0, 0, X(0x13), L(0x342C));
    text_init(&G, 0, 0, X(0x12), L(0x23C1));
    text_init(&H, 0, 0, X(0x25), D_L00_00221350);
    text_init(&I, 0, 0, X(0x21), D_L00_00221350);
    text_init(&J, 0, 0, X(0x1D), D_L00_00221350);
    text_init(&K, 0, 0, X(0x19), D_L00_00221350);
    text_init(&L, 0, 0, X(0x24), D_L00_00221350);
    text_init(&M, 0, 0, X(0x20), D_L00_00221350);
    text_init(&N, 0, 0, X(0x1C), D_L00_00221350);
    text_init(&O, 0, 0, X(0x18), D_L00_00221350);
    text_init(&P, 0, 0, X(0x26), L(0x301A));
    text_init(&Q, 0, 0, X(0x22), L(0x301B));
    text_init(&R, 0, 0, X(0x1E), L(0x301C));
    text_init(&S, 0, 0, X(0x1A), L(0x301D));
    text_init(&T, 0, 0, X(0x23), D_L00_00221350);
    text_init(&U, 0, 0, X(0x1F), D_L00_00221350);
    text_init(&V, 0, 0, X(0x1B), D_L00_00221350);
    text_init(&W, 0, 0, X(0x17), D_L00_00221350);

    dp = &d;
    item_init(&dp->b, 0xFFFFFFFF, 0, 0);
    dp->x40 = -1;
    d.count = 0x17;
    d.items[1] = &B.b;
    d.items[2] = &C.b;
    d.items[3] = &D.b;
    d.items[4] = &E.b;
    d.items[5] = &F.b;
    d.items[6] = &G.b;
    d.items[7] = &H.b;
    d.items[8] = &I.b;
    d.items[9] = &J.b;
    d.items[10] = &K.b;
    d.items[11] = &L.b;
    d.items[12] = &M.b;
    d.items[13] = &N.b;
    d.items[14] = &O.b;
    d.items[15] = &P.b;
    d.items[16] = &Q.b;
    d.items[17] = &R.b;
    d.items[18] = &S.b;
    d.items[19] = &T.b;
    d.items[20] = &U.b;
    d.items[21] = &V.b;
    d.items[22] = &W.b;
    d.items[0] = &A.b;
    func_L00_0071EE50(self, dp);
    return self;
}
