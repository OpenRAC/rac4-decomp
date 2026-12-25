/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EA47E8(s32 *table, u32 index);

// Look up an entry by index and store its field 0xC through the out pointer.
s32 func_01EC8F00(s32 *out, s32 *table, u32 index) {
    s32 *p;
    s32 ret = 0x17;
    if (out != 0) {
        *out = 0;
        if (index < 0x100) {
            p = (s32 *)func_01EA47E8(table, index);
            if (p != 0) {
                *out = p[3];
            }
            return 0;
        }
        ret = 8;
    }
    return ret;
}
