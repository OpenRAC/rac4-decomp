/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_00126BB0(s32);
extern s32 D_00498CF0[];
extern s32 D_004077D8[];

void func_L00_004F34F8(void)
{
    s32 v;

    v = D_00498CF0[0] - 1;
    D_00498CF0[0] = v;
    if (v == 0) {
        func_00126BB0(D_004077D8[0]);
    }
}
