/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"


typedef struct NetVtblObj {
    void (**vtbl)(void *);
} NetVtblObj;

extern s32 func_01EEE13C(void);
extern NetVtblObj *func_01EE9D40(s32, s32);
extern void func_01EE9D90(NetVtblObj *, s32, s32);
extern NetVtblObj *func_01EE506C(s32, s32);
extern void func_01EE5104(NetVtblObj *, s32, s32);

extern NetVtblObj *D_0016E438;
extern NetVtblObj *D_0016E43C;

void func_01EEF8F4(void) {
    s32 s1 = func_01EEE13C();

    if (D_0016E438 == 0) {
        NetVtblObj *s0 = (NetVtblObj *)func_01EE9D40(0x8AC4, s1);
        func_01EE9D90(s0, s1, 1);
        D_0016E438 = s0;
        ((void (*)(void *))s0->vtbl[9])(s0);
    }
    if (D_0016E43C == 0) {
        NetVtblObj *s0 = (NetVtblObj *)func_01EE506C(0x9B00, s1);
        func_01EE5104(s0, s1, 1);
        D_0016E43C = s0;
        ((void (*)(void *))s0->vtbl[9])(s0);
    }
}
