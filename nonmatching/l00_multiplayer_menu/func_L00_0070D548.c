/* cflags: -mno-split-addresses */
/*
 * SIZE ours 388 / disc 380. Record initialization and the fallback state reset use different scheduling.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0070D548 nonmatching/l00_multiplayer_menu/func_L00_0070D548.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    u8 f4;
    u8 pad5[3];
    s32 f8, fC;
    u8 f10;
    u8 pad11[0xF];
    s32 f20, f24, f28;
} Type1;

typedef struct {
    u8 pad0[0x34];
    s32 *f34;
} Type2;

extern Type1 D_003B1738[];
extern Type2 *D_002233A4;
extern s32 D_00172160[];
extern u8 D_003F40B8[], D_002233B8[];
extern s32 D_003F41B8[];
s32 D_00220B04 = 0, D_00220B0C = 0, D_00220B18 = 0, D_00220B1C = 0;
s32 D_00220B20 = 0, D_00220B24 = 0;
u8 D_00220B0A = 0, D_00220B14 = 0, D_00220B15 = 0, D_00220B28 = 0;

extern s32 func_001614A8(void);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_L00_0070E9C8(void);

/* Initialize the menu records and reset the state if setup fails. */
s32 func_L00_0070D548(void) {
    Type1 *entry;
    s32 initial, result, i;

    D_003B1738[0].f0 = *D_002233A4->f34;
    D_003B1738[0].f4 = func_001614A8() != 0;
    D_003B1738[0].f8 = D_00172160[5];
    initial = D_00220B04;
    for (entry = &D_003B1738[1]; entry < &D_003B1738[5]; ++entry) {
        entry->f0 = -1;
        entry->f4 = 0;
        entry->f8 = 0;
        entry->fC = -1;
        entry->f10 = 0;
        entry->f20 = 0;
        entry->f24 = -1;
        entry->f28 = initial;
    }
    D_00220B0C = -1;
    do {
        D_00220B0C = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    } while (D_00220B0C == -1);
    result = func_L00_0070E9C8();
    if (result == 0) {
        entry = &D_003B1738[0];
        entry->f28 = D_00220B04;
        entry->f0 = -1;
        entry->f24 = -1;
        D_003F40B8[0] = 0;
        entry->f4 = 0;
        entry->f8 = 0;
        entry->fC = -1;
        entry->f10 = 0;
        entry->f20 = 0;
        D_00220B0A = 0;
        for (i = 4; i >= 0; --i) D_003F41B8[i] = -1;
        D_00220B14 = 0;
        D_00220B0C = -1;
        D_00220B15 = 0;
        D_00220B18 = 0;
        D_00220B1C = -1;
        D_00220B20 = -1;
        D_00220B24 = -1;
        D_00220B28 = 0;
        D_002233B8[0] = 0;
    }
    return result;
}

