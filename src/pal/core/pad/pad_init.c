/* cflags: @ee29 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0013C268. */
#include "common.h"
#include "names/pal/core.h"

extern s32 func_0012A538(void *, s32, s32);

extern int kprintf();

typedef struct {
    u8 pad[0x24];
    s32 serve;
} PadRpcClient;

extern s32 D_00167C98;
extern s32 D_00167C9C;
extern PadRpcClient D_001AF040[];
extern char D_001950F8[];
extern char D_00195120[];
extern s32 pad_get_module_version(void);
extern s32 pad_init_module();

/* Binds the two pad RPC servers, waiting until each answers, checks that the pad module has
   major version 4, and initializes it. Returns 0 on a version mismatch. */
s32 func_0013B1D0__pal(s32 mode) {
    s32 i;
    s32 result;

    if (D_00167C98 == 0) {
        while (1) {
            func_0012A538(&D_001AF040[0], 0x80000100, 0);
            if (D_001AF040[0].serve != 0) {
                break;
            }
            i = 0x10000;
            do {
                i--;
            } while (i != -1);
        }
        while (1) {
            func_0012A538(&D_001AF040[1], 0x80000101, 0);
            if (D_001AF040[1].serve != 0) {
                break;
            }
            i = 0x10000;
            do {
                i--;
            } while (i != -1);
        }
        result = pad_get_module_version();
        if ((result >> 8) != 4) {
            if (D_00167C9C != 0) {
                kprintf(D_001950F8);
                kprintf(D_00195120, 4, 0, result >> 8, result & 0xFF);
            }
            return 0;
        }
    }
    result = pad_init_module(mode);
    D_00167C98 = 1;
    return result;
}
