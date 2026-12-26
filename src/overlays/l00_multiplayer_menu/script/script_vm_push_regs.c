/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    char pad[0x30];
    s32 stack_count;
    s32 stack_capacity;
    s64 *stack;
} ScriptVm;
extern void *func_004FAD00(void *, s32, s32);

/* Pushes the registers named by the flagged operands, last first, onto the VM value stack,
   growing it if needed. Returns 0 or 3. */
s32 script_vm_push_regs(ScriptVm *vm, s32 *operands, s32 count) {
    void *p;
    s64 *dst;
    s32 i;
    s32 n;
    s64 v;

    if (vm->stack_count + count >= vm->stack_capacity) {
        n = vm->stack_capacity * 8;
        p = func_004FAD00(vm->stack, n | 6, n);
        if (p == NULL) {
            return 3;
        }
        vm->stack = p;
        vm->stack_capacity += 6;
    }
    for (i = count - 1; i >= 0; i--) {
        if (operands[i] & 0x80) {
            dst = (s64 *)((vm->stack_count++ << 3) + (u32)vm->stack);
            if (operands[i] & 0x80) {
                v = ((s64 *)vm)[(operands[i] & 0xF) + 9];
            } else {
                v = operands[i];
            }
            *dst = v;
        }
    }
    return 0;
}
