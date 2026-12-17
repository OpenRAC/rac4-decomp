/* cflags: -G16 */
#include "common.h"

extern s32 D_L00_00222EB8;
extern s32 D_L00_00222EBC;
extern u8 D_L00_00222EA8[16];
extern u8 *D_L00_0032C400[];

void func_L00_00670708(void) {
    int i;
    u8 *ptr = D_L00_00222EA8;
    D_L00_00222EBC = 1;

    for (i = 0; i < D_L00_00222EB8; i++, ptr++) {
        *(u16 *)(D_L00_0032C400[*ptr] + 0x3C) |= 1;
    }
}
