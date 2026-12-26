/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct ScriptNode {
    long count;
    s32 depth;
    u8 _pC[0x18 - 0xC];
    struct ScriptNode *f18;
    struct ScriptNode *f1C;
    struct ScriptNode *f20;
    u8 _p24[0x28 - 0x24];
} ScriptNode;
typedef struct {
    u8 _p0[0x10];
    ScriptNode *f10;
    u8 _p14[0x3C - 0x14];
    s32 *node_labels;
    u8 _p40[0x48 - 0x40];
    long regs[16];
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
} ScriptVm;

/* Script instruction for navigation: stores the current node under a label (op 0), sets the flag
   and jumps (ops 1 to 3), or steps along the next, previous or child links a repeat count (ops 8
   to 10). Returns 0, 2 if a node is missing or 3 for an unknown op. */
/* Executes one node navigation instruction of a script VM: it stores the current node under a
 * label (op 0), sets the flag and jumps (ops 1 to 3), or walks a repeat count along the next,
 * previous or child links (ops 8 to 10), writing the steps left to a register when asked. Unknown
 * operations give 3 and a missing node 2.
 * Parameters: a0 the VM, op the operation, a2 the jump target or register, a3 and a4 the
 * operands. */
s32 script_vm_op_navigate(ScriptVm *vm, s32 op, s32 target, s32 count_operand, s32 label_high) {
    long count = 0;
    long start = 0;
    ScriptNode *node = 0;

    if (op & 8) {
        count = (count_operand & 0x80) ? *(vm->regs + (count_operand & 0xF)) : count_operand;
        start = count;
        if (vm->fD0 < 0) {
            return 2;
        }
        node = vm->f10 + vm->fD0;
    }
    switch (op) {
    case 0:
        vm->node_labels[count_operand | (label_high << 8)] = vm->fD0;
        return 0;
    case 1:
        vm->fD4 = 1;
        goto jump;
    case 2:
        vm->fD4 = 0;
        goto jump;
    case 3:
        goto jump;
    case 8:
        while (count > 0 && node->f20 != 0) {
            count--;
            node = node->f20;
        }
        break;
    case 9:
        while (count > 0 && node->f18 != 0) {
            count--;
            node = node->f18;
        }
        break;
    case 10:
        while (count > 0 && node->f1C != 0) {
            count--;
            node = node->f1C;
        }
        break;
    default:
        return 3;
    }
    if (target & 0x80) {
        *(vm->regs + (target & 0xF)) = start - count;
    } else if (count != 0) {
        return 2;
    }
    vm->fD0 = node - vm->f10;
    return 0;

jump:
    if (target != 0) {
        vm->fD0 = vm->node_labels[target];
    }
    return 0;
}
