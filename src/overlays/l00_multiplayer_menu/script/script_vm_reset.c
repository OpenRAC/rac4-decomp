/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct ScriptVm ScriptVm;
struct ScriptVm {
    char _p0[0x30];
    s32 stack_count;
    char _p34[0x9C];
    s32 current_node;
};

void libc_memset(void *, s32, s32);
void ber_node_table_init(s32, s32, s32, s32);
void script_vm_node_pool_free(s32);

/* Resets a script VM: empties its node table, stack and registers. */
void script_vm_reset(ScriptVm *vm) {
    s32 nodes;

    nodes = (void *)((u8 *)vm + 8);
    script_vm_node_pool_free(nodes);
    ber_node_table_init(nodes, 0, 0, 0);
    vm->stack_count = 0;
    vm->current_node = -1;
    libc_memset((void *)((u8 *)vm + 0x48), 0, 0x80);
}
