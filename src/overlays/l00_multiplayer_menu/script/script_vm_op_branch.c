/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 _p0[0x20];
    s32 f20;
    u8 _p24[4];
    s32 f28;
    u8 _p2C[0x40 - 0x2C];
    s32 *f40;
    long f48[16];
} Type1;

/* Script instruction for branches: jumps to a label on a zero, nonzero, negative or positive
   value, calls with a saved return position, or jumps to a given position. */
s32 script_vm_op_branch(Type1 *vm, s32 condition, s32 operand, s32 label, s32 label_high) {
    long value;
    s32 gt, eq, neg;
    s32 take_jump;

    label = label | (label_high << 8);
    value = (operand & 0x80) ? *(vm->f48 + (operand & 0xF)) : operand;
    gt = value > 0;
    eq = value == 0;
    neg = (u64)value >> 63;
    take_jump = 0;
     
    switch (condition) {
    case 0:
        take_jump = eq;
        break;
    case 1:
        take_jump = !eq;
        break;
    case 2:
        take_jump = eq;
    case 4:
        take_jump |= neg;
        break;
    case 3:
        take_jump = eq;
    case 5:
        take_jump |= gt;
        break;
    case 6:
        take_jump = 1;
        if (!(operand & 0x80)) {
            return 2;
        }
        *(vm->f48 + (operand & 0xF)) = vm->f20;
        break;
    case 7:
        vm->f20 = value;
        take_jump = 0;
        break;
    default:
        return 2;
    }
    if (take_jump != 0) {
        if (label >= vm->f28) {
            return 2;
        }
        vm->f20 = vm->f40[label];
    }
    return 0;
}
