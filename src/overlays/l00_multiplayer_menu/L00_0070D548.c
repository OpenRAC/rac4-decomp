#include "common.h"

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 f24;
    s32 f28;
} Type1;

typedef struct {
    u8 pad0[0x34];
    s32 *f34;
} Type2;

extern s32 func_001614A8(void);
extern s32 func_0012E370(void);
extern s64 func_0012FEB0(s32, s64);
extern s32 func_L00_0070E9C8(void);

extern Type2 *D_002233A4;
extern s32 D_00172174[];
extern u8 D_002233B8;
extern Type1 D_003B1738[];
extern u8 D_003F40B8[];
extern s32 D_003F41B8[];

s32 D_00220B04 = 4;
u8 D_00220B0A = 0;
s32 D_00220B0C = -1;
u8 D_00220B14 = 0;
u8 D_00220B15 = 0;
s32 D_00220B18 = 0;
s32 D_00220B1C = -1;
s32 D_00220B20 = -1;
s32 D_00220B24 = -1;
u8 D_00220B28 = 0;

static __inline__ void clear_slot(Type1 *slot) {
    slot->f0 = -1;
    slot->f4 = 0;
    slot->f8 = 0;
    slot->fC = -1;
    slot->f10 = 0;
    slot->f20 = 0;
    slot->f24 = -1;
    slot->f28 = D_00220B04;
}

/* Fills the first player slot with this player, clears the other four and opens the menu's message queue; without a menu it puts everything back. */
s32 func_L00_0070D548(void) {
    s32 i;
    s32 result;

    D_003B1738[0].f0 = *D_002233A4->f34;
    D_003B1738[0].f4 = func_001614A8() != 0;
    D_003B1738[0].f8 = D_00172174[0];
    for (i = 1; i < 5; i++) {
        clear_slot(&D_003B1738[i]);
    }
    D_00220B0C = -1;
    do {
        D_00220B0C = func_0012FEB0(func_0012E370(), 0x24000);
    } while (D_00220B0C == -1);
    result = func_L00_0070E9C8();
    if (result == 0) {
        clear_slot(&D_003B1738[0]);
        D_003F40B8[0] = 0;
        D_00220B0A = 0;
        for (i = 4; i >= 0; i--) {
            D_003F41B8[i] = -1;
        }
        D_00220B14 = 0;
        D_00220B15 = 0;
        D_00220B18 = 0;
        D_00220B1C = -1;
        D_00220B20 = -1;
        D_00220B24 = -1;
        D_00220B0C = -1;
        D_00220B28 = 0;
        D_002233B8 = 0;
    }
    return result;
}
