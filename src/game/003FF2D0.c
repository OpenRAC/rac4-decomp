/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"

s32 func_004076E0(Request *, PalRecordObject *, s32, s32);
s32 func_003FF2D0(Request *a, PalRecordObject *b, s32 c, s32 d) {
    s32 r = func_003FD5F8(a);
    if (r != 0) {
        return r;
    }
    r = func_003FF868(b);
    if (r != 0) {
        return r;
    }
    return func_004076E0(a, b, c, d);
}
