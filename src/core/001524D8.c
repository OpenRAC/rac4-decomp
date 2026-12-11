/* cflags: @ee296 -O2 -G0 -falign-loops=1 */
#include "common.h"

extern void func_00126BE0(s32);
extern void func_00126BC0(s32);
extern int func_00126BB0();
extern s32 func_0012A718();
extern int func_00152DB8();
extern s32 D_0016F8E4[];
extern s32 D_0016F8D8[];
extern void (*D_0016F8EC[])(s32);
extern s32 D_1B9300[];
extern s32 D_1B9340[];

s32 func_001524D8(void) {
    s32 val;
    s32 neg;

    val = D_0016F8E4[0];
    if (val != -1) {
        func_00126BE0(val);
        func_00152DB8(0, 0);
        if (D_0016F8D8[0] != 0) {
            if (D_0016F8EC[0] != 0) {
                D_0016F8EC[0](D_0016F8D8[0]);
            }
            D_0016F8D8[0] = 0;
        }
        func_0012A718(D_1B9300, 0x16, 0, D_1B9340, 0x20, D_1B9340, 0, 0, 0);
        D_1B9300[9] = 0;
        func_00126BC0(D_0016F8E4[0]);
        func_00126BB0(D_0016F8E4[0]);
        neg = -1;
        D_0016F8E4[0] = neg;
    }
    return 0;
}
