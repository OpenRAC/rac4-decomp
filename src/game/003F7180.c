/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
s32 func_003F6B90(s32, Request **);
s32 func_003F7180(void *a, s32 b, u32 c, u32 d) {
    Request *h;
    if (func_003F6B90(b, &h) != 0 || func_003F7090(h, a, c, d) != 0) {
        return -1;
    }
    return func_003F7118(h) == 0 ? 0 : -1;
}
