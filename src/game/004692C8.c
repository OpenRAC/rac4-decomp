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

extern u8 D_001719C8[];
extern s32 D_0021DAC0;
extern s32 D_00171BC0[];
extern s32 D_0021DE98;
extern s32 D_0021DEF8;
extern s32 D_0021DDB0;
extern u8 D_001FB5B8[];
extern u8 D_002055B8[];
extern u8 D_003D8130[];
extern u8 D_003D8310[];
extern s32 func_00138290(void *);
extern void func_00155A98(void *);
extern s32 func_00466458(s32 mode, s32 a, s32 b, s32 c);
extern s32 func_0045D358(void);
extern s32 func_00469508(void *, s32, void *);

static inline void settag(u8 *t, s32 i) {
    *(B8 *)(t + i * 32) = *(B8 *)&D_0021DAC0;
}

static inline u8 *card(void) {
    return D_001719C8;
}

s32 func_004692C8(s32 force) {
    u8 *mc;
    s32 lvl;

    func_00138290(&D_0021DAC0);
    func_00155A98(&D_0021DAC0);
    mc = card();
    if (*(s32 *)(mc + 0x1B0) == -1 || *(s16 *)(mc + *(s32 *)(mc + 0x1B0) * 0xD4 + 0x18) < 0) {
        return force == 0;
    }
    *(s32 *)(mc + 0x1E4) |= force;
    if (*(s32 *)(mc + 0x1E4) != 0) {
        if (force == 0) {
            func_00466458(7, 0, 0, 0);
        }
        if (*(s32 *)(mc + 0x1E4) != 0 && *(s32 *)(mc + 0x1C4) < 3 && *(s32 *)(mc + 0x1CC) < 0) {
            lvl = D_0021DE98;
            *(s32 *)(mc + 0x1B8) = (lvl - 1) % 20;
            ((Card *)mc)->e[((Card *)mc)->x18].x38 = D_00171BC0[0];
            ((Card *)mc)->e[((Card *)mc)->x18].x34 = lvl;
            ((Card *)mc)->e[((Card *)mc)->x18].x40 = D_0021DEF8;
            settag(mc + 0x44, *(s16 *)(mc + 0x18));
            ((Card *)mc)->e[((Card *)mc)->x18].x3C = func_0045D358();
            ((Card *)mc)->e[((Card *)mc)->x18].x4C = D_0021DDB0;
            func_00469508(D_001FB5B8, 0, D_003D8130);
            func_00469508(D_002055B8, *(s32 *)(mc + 0x1B8), D_003D8310);
            if (*(s32 *)(mc + 0x1CC) < 0) {
                *(s32 *)(mc + 0x1CC) = 0xF;
                *(s32 *)(mc + 0x1D0) = *(s32 *)(mc + 0x1B0);
            }
        }
    }
    return *(s32 *)(card() + 0x1CC) == 0xF;
}
