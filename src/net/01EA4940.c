/* cflags: @ee296 -O2 -G0 */
#include "net_address.h"

// Calls func_01EA8C68 with arg0 + 0x410 when arg0 and arg1 are both set; returns 0 then, 0x17 otherwise.
s32 func_01EA4940(u8 *arg0, const void *arg1) {
    s32 var_v0 = 0x17;
    if (arg1 != 0 && arg0 != 0) {
        func_01EA8C68(arg0 + 0x410, arg1);
        var_v0 = 0;
    }
    return var_v0;
}
