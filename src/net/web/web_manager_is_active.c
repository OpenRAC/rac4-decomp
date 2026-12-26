#include "common.h"
#include "names/net.h"

/* Returns the word at 0x1C, the manager's active flag. */
s32 web_manager_is_active(void *manager) {
    return *(s32 *)((u8 *)manager + 28);
}
