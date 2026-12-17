/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
s32 func_L00_0055A860(void *a, const void *b, u32 c, u32 d) {
    Request *h;
    if (func_L00_0055A270(b, &h) != 0 || func_L00_0055A770(h, a, c, d) != 0) {
        return -1;
    }
    return func_L00_0055A7F8(h) == 0 ? 0 : -1;
}
