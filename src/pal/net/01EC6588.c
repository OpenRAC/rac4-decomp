/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x2C];
    s32 (*f2C)(s32, s32, u8 *);
} Type1;
extern Type1 *D_00168220;
extern s32 func_01EA9850(u8 *arg0, u16 *arg1);
extern s32 func_01EC5328(s32 *);

/* Strips an optional 16-bit id from a 0x40-byte payload, hands it to the callback and advances the state. */
s32 func_01EC6588__pal(s32 *arg0, s32 arg1, u8 *arg2, s32 arg3) {
    u16 id;
    s32 val;
    s32 ret;

    val = 0xFFFF;
    if (arg1 == 0x1B) {
        func_01EA9850(arg2, &id);
        arg2 += 2;
        val = id;
        arg3 -= 2;
    }
    if (arg3 != 0x40) {
        return 2;
    }
    (*D_00168220->f2C)(arg0[0] & 0x7FFFFFFF, val, arg2);
    if (arg0[2] == 3) {
        ret = func_01EC5328(arg0);
        if (ret != 0) {
            return ret;
        }
        arg0[2] = 4;
    }
    return 0;
}
