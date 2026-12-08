#include "common.h"

typedef struct {
    s32 f0;
    u8 pad4[0x10];
    s32 f14;
    s32 f18;
    u8 pad1C[0x38];
} Entry;

typedef struct {
    u8 pad0[0x25CC];
    s32 state;
    u8 pad25D0[0x850];
    f32 health;
} Hero;

extern Entry D_002F33B8[];
extern s32 D_0021EDC4;
/* Keep the retail gp-relative load. The strong definition is in src/pal/game/004CDA88.c. */
s32 D_0021EE54 __attribute__((weak)) = 0;
extern void *func_00510BE8(s32 arg0);
extern s32 func_0053F550(void *object);

// Tests entry index of D_002F33B8 against D_0021EDC4, owner, its flags and its hero's health and state; returns 0 or 1.
s32 func_004980B0(s32 index, s32 owner) {
    Entry *entry = &D_002F33B8[index];
    Hero *hero = func_00510BE8(index);
    s32 state;

    if (D_0021EDC4 != -2) {
        return 0;
    }
    if (owner != 0 && owner == entry->f18) {
        return 1;
    }
    if (entry->f14 != 0) {
        return 0;
    }
    if (D_0021EE54 != 1 && entry->f0 == 1 && hero != NULL) {
        if (hero->health <= 0.0f) {
            return 0;
        }
        state = hero->state;
        if (state == 0x39 || state == 0x68 || state == 0x6A || state == 0x76 || state == 0x7A ||
            state == 0x7B || state == 0x7E || state == 0x7F || state == 0x94 || state == 0x99 ||
            func_0053F550(hero) != 0) {
            return 0;
        }
    }
    return 1;
}
