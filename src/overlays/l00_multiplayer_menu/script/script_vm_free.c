/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

void func_004FAD28(void *);
void script_vm_node_pool_free(s32);

/* Frees a script VM: its node table and buffers, and the VM itself if it was heap allocated. */
void script_vm_free(u8 *vm) {
    script_vm_node_pool_free((s32)(vm + 8));
    if (*(void **)(vm + 0x3C) != 0) {
        func_004FAD28(*(void **)(vm + 0x3C));
    }
    if (*(void **)(vm + 0x40) != 0) {
        func_004FAD28(*(void **)(vm + 0x40));
    }
    if (*(void **)(vm + 0x38) != 0) {
        func_004FAD28(*(void **)(vm + 0x38));
    }
    if (*(u64 *)(vm + 0xE0) & 1) {
        func_004FAD28(vm);
    }
}
