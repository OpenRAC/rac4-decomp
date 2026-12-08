/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"

s32 func_01EA7248(NetTransferQueue *arg0, s32 *arg1) {
    if (arg0 == NULL) {
        return 2;
    }
    if (arg1 == NULL) {
        return 2;
    }
    *arg1 = arg0->f8 - arg0->fC;
    return 0;
}
