/* PAL near miss.
 * BYTES 25/76 (16 words differ). The comparison registers and load order
 * differ. The middle record pointer uses its PAL data symbol.
 * Reproduce with:
 * python3 tools/check_func.py --version pal func_L01_00530C70 nonmatching/pal/l01_dreadzone_station/func_L01_00530C70.c --diff
 */
#include "common.h"
#include "pal/level01_scene_data.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_0023F774;
extern u8 *D_0021E380;
extern u8 D_0021E390[];
u8 *D_0021E3A0 = D_0021E390;
extern u8 *D_0021E3C0;
extern u8 D_003B4130[];
extern u8 D_003B40F0[];

/* Pick a 16-byte record from the station table and publish its address. */
void func_L01_00530C70(void) {
    s32 value;
    u8 *src;

    value = D_0023F774;
    if (value >= 0x6D6) {
        src = D_0021E3C0;
    } else if (value < 0x50C) {
        src = D_0021E380;
    } else {
        src = D_0021E3A0;
    }
    *(u128 *)D_003B4130 = *(u128 *)src;
    D_0022FFA0.f4 = D_003B40F0;
}
