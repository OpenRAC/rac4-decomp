/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    long f0;
    long f8;
    u32 f10;
    u8 f14;
    u8 _p15[3];
} ScriptNode;
typedef struct {
    u8 _p0[0x10];
    u8 *f10;
    u8 _p14[0x48 - 0x14];
    long f48[16];
    s32 fC8;
    s32 fCC;
    s32 fD0;
} ScriptVm;
extern s32 ber_node_get_integer(void *, long *);

/* Script instruction that reads the current node: op 0 stores its class bits, tag and flag bits
   in registers, op 1 reads its integer value (of a copy retagged as INTEGER when asked). Returns
   0 or 2. */
s32 script_vm_op_node_value(ScriptVm *vm, s32 op, s32 operand1, s32 operand2, s32 operand3) {
    ScriptNode *node;
    ScriptNode node_copy;
    ScriptNode *source;

    if (vm->fD0 < 0) {
        return 2;
    }
    node = (ScriptNode *)(vm->f10 + vm->fD0 * 0x28);
    if (op == 0) {
        if (operand1 & 0x80) {
            *(vm->f48 + (operand1 & 0xF)) = node->f14 & 0xC0;
        }
        if (operand2 & 0x80) {
            *(vm->f48 + (operand2 & 0xF)) = node->f10;
        }
        if (operand3 & 0x80) {
            *(vm->f48 + (operand3 & 0xF)) = node->f14 & 0x2F;
        }
        return 0;
    }
     
    if (op != 1) {
        return 2;
    }
    if (operand1 & 0x80) {
        if (operand2 & 0x80) {
            operand2 = *(vm->f48 + (operand2 & 0xF));
        }
        if (operand2 != 0) {
            node_copy = *node;
            node->f10 = 2;
            source = &node_copy;
        } else {
            source = node;
        }
        return ber_node_get_integer(source, vm->f48 + (operand1 & 0xF));
    }
    return 2;
}
