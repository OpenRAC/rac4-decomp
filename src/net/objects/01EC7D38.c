/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"
#include "names/net.h"

extern s32 func_01EABC68(u32 *out);
extern void dme_write_le32(void *, s32);
extern s32 func_01EC3460();
extern s32 func_01EC3498();
extern s32 func_01EC7920(s32, void *, s32, s32);

/* Returns the nonzero result of func_01EC3460 if it fails; otherwise, when arg0 is nonzero, reads a word through func_01EABC68, passes it with a stack buffer to `dme_write_le32`, and returns func_01EC7920 on that buffer; else returns 2. */
s32 func_01EC7D38(s32 arg0, s32 arg1) {
    s32 ret;
    s32 res;
    s32 buf[4];
    u32 x;

    ret = func_01EC3460();
    if (ret != 0) {
        return ret;
    }
    res = 2;
    if (arg0 != 0) {
        func_01EABC68(&x);
        dme_write_le32(buf, x);
        res = func_01EC7920(arg1, buf, 4, 0x2D);
    }
    func_01EC3498();
    return res;
}
