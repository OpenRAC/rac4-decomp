/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    long count;
    s32 depth;
} C;

typedef struct {
    u8 _p0[0x10];
    u8 *f10;
    u8 _p14[0x48 - 0x14];
    long registers[16];
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
    C *fD8;
} ScriptVm;

/* Script instruction that stores add, subtract, multiply, divide, modulo, or, and or xor of two
   operands in a register. Returns 5 on division by zero. */
/* Script opcode: stores the result of a 64-bit operation on two operands into a register. */
s32 script_vm_op_math(ScriptVm *vm, s32 op, s32 target, s32 operand1, s32 operand2) {
    long *result;
    long x, y;

    if (!(target & 0x80)) {
        return 2;
    }
    result = vm->registers + (target & 0xF);
    x = (operand1 & 0x80) ? *(vm->registers + (operand1 & 0xF)) : operand1;
    y = (operand2 & 0x80) ? *(vm->registers + (operand2 & 0xF)) : operand2;
    switch (op) {
    case 0:
        *result = x + y;
        break;
    case 1:
        *result = x - y;
        break;
    case 2:
        *result = x * y;
        break;
    case 3:
        if (y == 0) {
            return 5;
        }
        *result = x / y;
        break;
    case 4:
        if (y == 0) {
            return 5;
        }
        *result = x % y;
        break;
    case 5:
        *result = x | y;
        break;
    case 6:
        *result = x & y;
        break;
    case 7:
        *result = x ^ y;
        break;
    default:
        return 2;
    }
    return 0;
}
