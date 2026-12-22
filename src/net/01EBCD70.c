/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct CbObj {
    u8 pad0[0x24];
    void (*f24)(s32, s32, u8 *);
} CbObj;

typedef struct Msg42 {
    u8 f0[2];
    u8 f2[0x40];
} Msg42;

extern CbObj *D_001681A0;

s32 func_01EBCD70(s32 arg0, s32 arg1, Msg42 *arg2) {
    Msg42 msg;

    if (D_001681A0 != 0) {
        msg = *arg2;
        D_001681A0->f24(-1, 0, msg.f2);
    }
    return 0;
}
