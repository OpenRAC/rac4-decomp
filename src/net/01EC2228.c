/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"

void func_01EC2228(s32 arg0, s32 arg1, s32 arg2, NetAddressWords arg3, s32 arg4, NetAddressSession *arg5) {
    if (arg5 != NULL) {
        arg5->f84 = 0;
        arg5->fB0(arg5, arg1, arg3, arg4, arg5->fB4);
    }
}
