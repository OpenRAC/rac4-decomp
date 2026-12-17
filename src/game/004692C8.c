/* cflags: */
/* C from the PAL source src/pal/game/00469B80.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct B8 {
    u8 b[8];
} B8;

typedef struct Ent {
    s32 x34;
    s32 x38;
    s32 x3C;
    s32 x40;
    B8 x44;
    s32 x4C;
    u8 pad50[4];
} Ent;

typedef struct Card {
    u8 pad0[0x18];
    s16 x18;
    u8 pad1A[0x1A];
    Ent e[8];
} Card;

extern u8 D_00171948[];
extern s32 D_0021DA40;
extern s32 D_00171B40[];
extern s32 D_0021DE10;
extern s32 D_0021DE70;
extern s32 D_0021DD28;
extern u8 D_001FB530[];
extern u8 D_00205530[];
extern u8 D_003D80F0[];
extern u8 D_003D82D0[];
extern s32 func_00138290(void *);
extern void func_00155A98(void *);
extern s32 func_00465C10(s32 mode, s32 a, s32 b, s32 c);
extern s32 func_0045CB60(void);
extern s32 func_00468C78(void *, s32, void *);

static inline void settag(u8 *t, s32 i) {
    *(B8 *)(t + i * 32) = *(B8 *)&D_0021DA40;
}

static inline u8 *card(void) {
    return D_00171948;
}

s32 func_004692C8(s32 force) {
    u8 *mc;
    s32 lvl;

    func_00138290(&D_0021DA40);
    func_00155A98(&D_0021DA40);
    mc = card();
    if (*(s32 *)(mc + 0x1B0) == -1 || *(s16 *)(mc + *(s32 *)(mc + 0x1B0) * 0xD4 + 0x18) < 0) {
        return force == 0;
    }
    *(s32 *)(mc + 0x1E4) |= force;
    if (*(s32 *)(mc + 0x1E4) != 0) {
        if (force == 0) {
            func_00465C10(7, 0, 0, 0);
        }
        if (*(s32 *)(mc + 0x1E4) != 0 && *(s32 *)(mc + 0x1C4) < 3 && *(s32 *)(mc + 0x1CC) < 0) {
            lvl = D_0021DE10;
            *(s32 *)(mc + 0x1B8) = (lvl - 1) % 20;
            ((Card *)mc)->e[((Card *)mc)->x18].x38 = D_00171B40[0];
            ((Card *)mc)->e[((Card *)mc)->x18].x34 = lvl;
            ((Card *)mc)->e[((Card *)mc)->x18].x40 = D_0021DE70;
            settag(mc + 0x44, *(s16 *)(mc + 0x18));
            ((Card *)mc)->e[((Card *)mc)->x18].x3C = func_0045CB60();
            ((Card *)mc)->e[((Card *)mc)->x18].x4C = D_0021DD28;
            func_00468C78(D_001FB530, 0, D_003D80F0);
            func_00468C78(D_00205530, *(s32 *)(mc + 0x1B8), D_003D82D0);
            if (*(s32 *)(mc + 0x1CC) < 0) {
                *(s32 *)(mc + 0x1CC) = 0xF;
                *(s32 *)(mc + 0x1D0) = *(s32 *)(mc + 0x1B0);
            }
        }
    }
    return *(s32 *)(card() + 0x1CC) == 0xF;
}
