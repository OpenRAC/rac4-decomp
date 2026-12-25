/* cflags: -G16 */
#include "common.h"

extern s32 D_L00_00222FB8;
extern s32 D_L00_00222FBC;
extern u8 D_L00_00222FA8[16];
extern u8 *D_L00_0032C400[];

void func_L00_00673D78(void) {
    int i;
    u8 *ptr = D_L00_00222FA8;
    D_L00_00222FBC = 1;

    for (i = 0; i < D_L00_00222FB8; i++, ptr++) {
        *(u16 *)(D_L00_0032C400[*ptr] + 0x3C) |= 1;
    }
}
