/* PAL SCES_532.85 near miss.
 * SIZE ours 384 / disc 392. Known-address comparison improves from 153 to 109 differing bytes on the same 384-byte overlap. Three calls resolve; ten of 22 reference positions differ. Reuse the existing small-data owners before integration.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_007110B0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_007110B0.c --diff
 */
#include "common.h"

typedef struct {
    s32 f00;
    u8 f04;
    s32 f08;
    s32 f0C;
    u8 f10;
    u8 pad11[15];
    s32 f20;
    s32 f24;
    s32 f28;
} Type1;

extern s32 func_L00_0070D100(s32, s32, s32);
extern void func_L00_0070D160(s32, s32);
extern void func_00162968(s32, s32);
extern s8 D_003F40B8[];
extern s32 D_003F41B8[];
extern s32 D_003F41D0[];
extern s32 D_004D78A8[];
extern Type1 D_003B1738[];
extern u8 D_002234B8;
s32 D_L00_00220BC4 = 0;
u8 D_L00_00220BC8 = 0;
u8 D_L00_00220BC9 = 0;
u8 D_L00_00220BCA = 0;
s32 D_L00_00220BCC = 0;
u8 D_L00_00220BD4 = 0;
u8 D_L00_00220BD5 = 0;
s32 D_L00_00220BD8 = 0;
s32 D_L00_00220BDC = 0;
s32 D_L00_00220BE0 = 0;
s32 D_L00_00220BE4 = 0;
u8 D_L00_00220BE8 = 0;

/* Reset menu request state and register the menu callback table. */
void func_L00_007110B0(void)
{
    s32 i;
    s32 j;
    s32 *word;
    s32 remaining;

    s32 value;
    Type1 *entry; Type1 *end;
    D_L00_00220BC8 = 1;
    D_003F40B8[0] = 0;
    D_L00_00220BC9 = 0;
    D_L00_00220BCA = 0;

    for (i = 4; i >= 0; --i)
        D_003F41B8[i] = -1;
    D_L00_00220BCC = -1;
    D_L00_00220BD4 = 0;
    D_L00_00220BD5 = 0;
    D_L00_00220BD8 = 0;
    D_L00_00220BDC = -1;
    D_L00_00220BE0 = -1;
    D_L00_00220BE4 = -1;
    D_L00_00220BE8 = 0;
    D_002234B8 = 0;
    for (i = 0; i < 15; i++) {
        D_003F41D0[i] = func_L00_0070D100(D_004D78A8[i], 0, 0);
        for (j = 0; j < 2; j++)
            func_L00_0070D160(D_003F41D0[i], j);
    }
    value = D_L00_00220BC4;
    entry = D_003B1738; end = entry + 5;
    do {
        entry->f00 = -1;
        entry->f04 = 0;
        entry->f08 = 0;
        entry->f0C = -1;
        entry->f10 = 0;
        entry->f20 = 0;
        entry->f24 = -1;
        entry->f28 = value;
        entry++;
    } while ((s32)entry < (s32)end);
    func_00162968(5, (s32)D_003F41B8);
}
