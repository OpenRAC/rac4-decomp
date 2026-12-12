/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef void (*Fn)(s32, s32, s32, s32, s32);

typedef struct Type1 {
    u32 f0;
    char _p4[4];
    s32 f8;
    char _pC[0x64 - 0xC];
    s32 f64;
    char _p68[4];
    u8 f6C;
    char _p6D[0x78 - 0x6D];
    s32 f78;
    char _p7C[0xA0 - 0x7C];
    s32 fA0;
    Fn fA4;
} Type1;

extern s32 func_01EA9850(u8 *arg0, u16 *arg1);
extern s32 func_01EC51F8(u32 i);

/* reads a 16-bit value from the message, stores it and reports it through the object's callback */
s32 func_01EC6150(Type1 *p, s32 arg1, u8 *arg2, u32 arg3) {
    s32 ret = 0xCB20;
    u32 one = 1;
    u16 v;
    u32 id;

    if (arg3 > one) {
        func_01EA9850(arg2, &v);
        p->f78 = v;
        if (p->f6C == 0) {
            p->f78 = one;
        }
        p->f8 = 8;
        if (p->fA4 != 0) {
            id = p->f0;
            p->fA4(p->fA0, 1, p->f64, p->f78, 0);
            if (func_01EC51F8(id) == 0) {
                ret = 0xCB23;
                goto end;
            }
        }
        ret = 0;
    }
end:
    return ret;
}
