#include "common.h"
#include "names/pal/levels.h"

typedef struct ScriptVm {
    char pad[0x30];
    s32 stack_count;
    s32 f34;
    s64 *stack;
} ScriptVm;

/* Pops values from the VM stack into the registers named by the flagged operands. Returns 4 if
   the stack is empty, else 0. */
s32 script_vm_pop_regs(ScriptVm *vm, s32 *operands, s32 count) {
    s32 i;
    s32 operand;

    if (vm->stack_count == 0) {
        return 4;
    }
    for (i = 0; i < count; i++) {
        operand = operands[i];
        if (operand & 0x80) {
            ((s64 *)vm)[(operand & 0xF) + 9] = vm->stack[--vm->stack_count];
        }
    }
    return 0;
}
