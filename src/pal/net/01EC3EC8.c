/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x6C];
    u8 f6C;
    u8 pad6D[0x2F];
    s32 f9C;
} Type1;
extern s32 func_01EC3460();
extern Type1 *func_01EC5280(s32);
extern s32 func_01EC5618(s32, s32, s32, u8 *, s32, s32);
extern void func_01EC3498(void);

/* Under the lock, stores a mode byte below 0x10 in the connection and sends it as a one-byte message. */
s32 func_01EC3EC8(s32 arg0, u8 arg1) {
    u8 val;
    s32 err;
    s32 ret;
    Type1 *p;

    err = func_01EC3460();
    if (err != 0) {
        return err;
    }
    ret = 2;
    if ((arg1 & 0xF0) == 0) {
        p = func_01EC5280(arg0);
        if (p != 0) {
            p->f6C = arg1;
            val = arg1;
            ret = func_01EC5618(p->f9C, 0xD, 0xFFFF, &val, 1, 0x40);
        }
    }
    func_01EC3498();
    return ret;
}
