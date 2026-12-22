/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"

typedef struct Type2 Type2;
struct Type2 {
    u8 f0;
    char _p1[0x3];
    NetAddressWords f4;
    char _pC[0x10];
    void (*f1C)(s32, u8 *, s32);
};

extern s32 func_01EA8D80(void);
extern s32 func_01EA42D8(s32);
extern void func_0011A518(void *, s32, s32);
extern Type2 D_001AFDA8[];
extern s32 D_00167F6C[];

s32 func_01EA4D10(void)
{
    u8 buf[0x10];
    u32 i;

    for (i = 0; i < 0x100; i++) {
        Type2 *e = &D_001AFDA8[i];
        if (e->f0 == 1 || e->f0 == 2) {
            e->f0 = 4;
        }
        if (e->f0 == 4) {
            func_01EA8C38(buf, e->f4);
            if (e->f1C != NULL) {
                e->f1C(0xE, buf, 0);
                e->f1C = NULL;
            }
            e->f0 = 0;
        }
    }

    if (D_00167F6C[0] != 0) {
        s32 r = func_01EA42D8(func_01EA8D80());
        if (r != 0) {
            return r;
        }
        D_00167F6C[0] = 0;
    }

    func_0011A518(D_001AFDA8, 0, 0x2000);
    return 0;
}
