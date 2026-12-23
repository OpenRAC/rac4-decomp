/* cflags: @ee29 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp PAL's func_0013C268. */
#include "common.h"

extern s32 func_0012A538(void *, s32, s32);

extern int func_001294F0();

typedef struct {
    u8 pad[0x24];
    s32 serve;
} RpcClient;

extern s32 D_00167C18;
extern s32 D_00167C1C;
extern RpcClient D_001AEFC0[];
extern char D_00195078[];
extern char D_001950A0[];
extern s32 func_0013C280(void);
extern s32 func_0013B368();

s32 func_0013B1D0(s32 mode) {
    s32 i;
    s32 r;

    if (D_00167C18 == 0) {
        while (1) {
            func_0012A538(&D_001AEFC0[0], 0x80000100, 0);
            if (D_001AEFC0[0].serve != 0) {
                break;
            }
            i = 0x10000;
            do {
                i--;
            } while (i != -1);
        }
        while (1) {
            func_0012A538(&D_001AEFC0[1], 0x80000101, 0);
            if (D_001AEFC0[1].serve != 0) {
                break;
            }
            i = 0x10000;
            do {
                i--;
            } while (i != -1);
        }
        r = func_0013C280();
        if ((r >> 8) != 4) {
            if (D_00167C1C != 0) {
                func_001294F0(D_00195078);
                func_001294F0(D_001950A0, 4, 0, r >> 8, r & 0xFF);
            }
            return 0;
        }
    }
    r = func_0013B368(mode);
    D_00167C18 = 1;
    return r;
}
