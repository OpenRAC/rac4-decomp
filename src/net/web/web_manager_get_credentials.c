/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Returns pointers to three strings in the manager and the number at 0x312C. */
void web_manager_get_credentials(u8 *manager, void **arg1, void **arg2, s32 *arg3, void **arg4) {
    *arg1 = manager + 0x30DC;
    *arg2 = manager + 0x30FC;
    *arg4 = manager + 0x311C;
    *arg3 = *(s32 *)(manager + 0x312C);
}
