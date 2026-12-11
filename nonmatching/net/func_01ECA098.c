/* Not matching yet: BYTES 1/136 (tools/try_func.py func_01ECA098 --diff). Not part of the build. */
/* Uses the shared transfer-record table and s32 dispatcher contract; one loop branch remains. */
/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"

extern s32 func_01EC9CB0(s32);

s32 func_01ECA098(void) {
    u32 i;
    for (i = 0; i < *(u32 *)(D_00167F38 + 0x100); i++) {
        if (D_001B7258.f17C[i] == 0) {
        } else {
            func_01EC9CB0(i);
        }
    }
    return 0;
}
