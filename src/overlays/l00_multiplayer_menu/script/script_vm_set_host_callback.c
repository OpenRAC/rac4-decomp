#include "common.h"
#include "names/levels.h"

/* Sets the host callback of a script VM and returns 0. */
s32 script_vm_set_host_callback(u8 *vm, s32 callback) {
    *(s32 *)(vm + 0xC8) = callback;
    return 0;
}
