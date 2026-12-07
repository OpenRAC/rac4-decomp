/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
};

typedef struct Type2 Type2;
struct Type2 {
    u8 f0;
    char _p1[0x3];
    Type1 f4;
    char _pC[0x10];
    void (*f1C)(s32, u8 *, s32);
};

extern s32 func_01EA8C38(u8 *out, Type1 value);
extern s32 func_01EA8D80(void);
extern s32 func_01EA42D8(s32);
extern void func_0011A518(void *, s32, s32);
extern Type2 D_001AFE28[];
extern s32 D_00167FEC[];

/* Moves entries in state 1 or 2 to state 4, notifies and clears every state-4 entry, then releases the held handle and clears the table. */
s32 func_01EA4D10(void) {
    u8 buf[16];
    Type2 *p;
    u32 i;
    s32 ret;

    p = D_001AFE28;
    for (i = 0; i < 0x100; i++, p++) {
        if ((u8)(p->f0 - 1) < 2) {
            p->f0 = 4;
        }
        if (p->f0 == 4) {
            func_01EA8C38(buf, p->f4);
            if (p->f1C != NULL) {
                p->f1C(0xE, buf, 0);
                p->f1C = NULL;
            }
            p->f0 = 0;
        }
    }
    if (D_00167FEC[0] != 0) {
        ret = func_01EA42D8(func_01EA8D80());
        if (ret != 0) {
            return ret;
        }
        D_00167FEC[0] = 0;
    }
    func_0011A518(D_001AFE28, 0, 0x2000);
    return 0;
}
