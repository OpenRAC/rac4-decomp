/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"

s32 func_01EA0728(void *arg0) {
    NetConfiguredAddressValue x;
    if (arg0 == NULL) {
        return 0x17;
    }
    func_01EA02C8(&x);
    func_01EA8C38(arg0, x.words);
    return 0;
}
