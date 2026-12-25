#include "common.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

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
extern s32 current_level;
extern s32 D_0021DEF8;
extern s32 D_0021DDB0;
extern u8 D_001FB5B8[];
extern u8 D_002055B8[];
extern u8 save_common_sections[];
extern u8 save_repeated_sections[];
extern s32 func_00138290__pal(void *);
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

/* Requests a save to the selected card: packs the common sections and this level's repeated
   sections and queues operation 0xF. Returns whether that operation is queued, or whether force
   is 0 when no card can be saved to. */
s32 func_00469B80(s32 force) {
    u8 *memcard;
    s32 level;

    func_00138290__pal(&D_0021DAC0);
    func_00155A98(&D_0021DAC0);
    memcard = card();
    if (*(s32 *)(memcard + 0x1B0) == -1 || *(s16 *)(memcard + *(s32 *)(memcard + 0x1B0) * 0xD4 + 0x18) < 0) {
        return force == 0;
    }
    *(s32 *)(memcard + 0x1E4) |= force;
    if (*(s32 *)(memcard + 0x1E4) != 0) {
        if (force == 0) {
            func_00466458(7, 0, 0, 0);
        }
        if (*(s32 *)(memcard + 0x1E4) != 0 && *(s32 *)(memcard + 0x1C4) < 3 && *(s32 *)(memcard + 0x1CC) < 0) {
            level = current_level;
            *(s32 *)(memcard + 0x1B8) = (level - 1) % 20;
            ((Card *)memcard)->e[((Card *)memcard)->x18].x38 = D_00171BC0[0];
            ((Card *)memcard)->e[((Card *)memcard)->x18].x34 = level;
            ((Card *)memcard)->e[((Card *)memcard)->x18].x40 = D_0021DEF8;
            settag(memcard + 0x44, *(s16 *)(memcard + 0x18));
            ((Card *)memcard)->e[((Card *)memcard)->x18].x3C = func_0045D358();
            ((Card *)memcard)->e[((Card *)memcard)->x18].x4C = D_0021DDB0;
            func_00469508(D_001FB5B8, 0, save_common_sections);
            func_00469508(D_002055B8, *(s32 *)(memcard + 0x1B8), save_repeated_sections);
            if (*(s32 *)(memcard + 0x1CC) < 0) {
                *(s32 *)(memcard + 0x1CC) = 0xF;
                *(s32 *)(memcard + 0x1D0) = *(s32 *)(memcard + 0x1B0);
            }
        }
    }
    return *(s32 *)(card() + 0x1CC) == 0xF;
}
