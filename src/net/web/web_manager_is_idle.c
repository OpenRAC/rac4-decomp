#include "common.h"
#include "names/net.h"

/* Returns 1 when both of the manager's pages are in state 0. */
s32 web_manager_is_idle(u8 *manager) {
    s32 v1 = 0;
    u8 *page = *(u8 **)(manager + 0xA4);
    if (*(s32 *)(page + 0x5B10) == 0) {
        page = *(u8 **)(manager + 0xA8);
        v1 = *(s32 *)(page + 0x5B10) == 0;
    }
    return v1;
}
