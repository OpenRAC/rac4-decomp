/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 _p0[0x1C];
    long *program;
    s32 position;
    u8 _p24[0x48 - 0x24];
    long registers[16];
} ScriptVm;

/* Script instruction that loads a register: op 0 sets a 16 bit immediate, op 1 adds a high half,
   op 2 reads the next program word. Returns 0 or 2. */
s32 script_vm_op_load(ScriptVm *vm, s32 op, s32 target, s32 byte_low, s32 byte_high) {
    long *dest;

    if (!(target & 0x80)) {
        return 2;
    }
    dest = vm->registers + (target & 0xF);
    switch (op) {
    case 0:
        *dest = byte_low | (byte_high << 8);
        break;
    case 1:
        *dest = *(u16 *)dest | ((long)(byte_low | (byte_high << 8)) << 16);
        break;
    case 2:
        *dest = vm->program[vm->position++];
        break;
    default:
        return 2;
    }
    return 0;
}
