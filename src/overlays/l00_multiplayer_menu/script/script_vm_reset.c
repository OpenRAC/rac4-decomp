/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x30];
    s32 f30;
    char _p34[0x9C];
    s32 fD0;
};

void libc_memset(void *, s32, s32);
void ber_node_table_init(s32, s32, s32, s32);
void func_L00_005534B0(s32);

/* Resets a script VM: empties its node table, stack and registers. */
void script_vm_reset(Type1 *vm) {
    s32 nodes;

    nodes = (void *)((u8 *)vm + 8);
    func_L00_005534B0(nodes);
    ber_node_table_init(nodes, 0, 0, 0);
    vm->f30 = 0;
    vm->fD0 = -1;
    libc_memset((void *)((u8 *)vm + 0x48), 0, 0x80);
}
