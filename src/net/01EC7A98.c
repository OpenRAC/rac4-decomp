/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"

extern s32 func_01EA9828(u8 *arg0, s32 arg1);
extern s32 func_01EC3460();
extern s32 func_01EC3498();
extern s32 func_01EC5280();
extern s32 func_01EC5618();

/* Looks up an entry, and if found sends a request built from its field at 0x9C. */
s32 func_01EC7A98(s32 arg0, s32 arg1) {
    s32 r2;
    s32 ret;
    u8 buf[0x10];

    ret = func_01EC3460();
    if (ret != 0) {
        return ret;
    }
    r2 = 2;
    arg0 = func_01EC5280(arg0);
    if (arg0 != 0) {
        func_01EA9828(buf, arg1 & 0xFFFF);
        r2 = func_01EC5618(*(s32 *)(arg0 + 0x9C), 0x35, 0xFFFF, buf, 2, 0);
    }
    func_01EC3498();
    return r2;
}
