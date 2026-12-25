#include "common.h"
#include "names/levels.h"

extern s32 script_vm_push_regs(void *, void *, s32);
extern s32 script_vm_pop_regs(void *, void *, s32);

/* Script instruction for the value stack: op 0 pushes and op 1 pops three registers; other ops
   return 2. */
s32 script_vm_op_stack(void *vm, s32 op, s32 arg2, s32 arg3, s32 arg4) {
    s32 var_v0;
    s32 operands[3];
    s32 temp_v0;

    operands[0] = arg2;
    operands[1] = arg3;
    operands[2] = arg4;
    if (op == 0) {
        temp_v0 = script_vm_push_regs(vm, operands, 3);
        if (temp_v0 != 0) {
            return temp_v0;
        }
        goto block_5;
    }
    if (op == 1) {
        var_v0 = script_vm_pop_regs(vm, operands, 3);
        if (var_v0 == 0) {
block_5:
            var_v0 = 0;
        }
    } else {
        var_v0 = 2;
    }
    return var_v0;
}
