/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x48];
    long registers[16];
} Machine;

/* The value of an operand: a register of the machine when bit 7 is set, else the number itself. */
s32 script_vm_operand_value(Machine *machine, s32 unused, s32 operand) {
    s32 value;

    if (operand & 0x80) {
        long *place = &machine->registers[operand & 0xF];

        value = *place;
    } else {
        value = operand;
    }
    return value;
}
