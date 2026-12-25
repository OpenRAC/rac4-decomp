/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Runs the script VM from the start, calling the host callback before each step when enabled.
   Returns 0 at the end, a handler status, or 9 if the program counter runs past the end. */
s32 script_vm_run(u8 *vm, s32 host_arg) {
    u64 *program;
    s32 trace;
    s32 status;
    u32 opcode;
    u64 instruction;
    s32 idx;

    status = 0;
    *(s32 *)(vm + 0x20) = 0;
    trace = *(s64 *)(vm + 0xE0) & 2;
    program = *(u64 **)(vm + 0x1C);
    if (trace) {
        if (*(s32 *)(vm + 0xC8) == 0) trace = 0;
    }
    *(s32 *)(vm + 0xCC) = host_arg;
    for (;;) {
        if (*(s32 *)(vm + 0x20) > *(s32 *)(vm + 0x18)) return 9;
        if (trace) {
            status = ((s32 (*)(u8 *, s32, u8 *, u32, s64, s64))*(s32 *)(vm + 0xC8))(vm, *(s32 *)(vm + 0xCC), vm + 0x48, 0xFFFFFFFF, 0, 0);
            if (status != 0) break;
        }
        idx = *(s32 *)(vm + 0x20);
        instruction = program[idx];
        *(s32 *)(vm + 0x20) = idx + 1;
        if (instruction == 0) return status;
        opcode = instruction & 0xFF;
        status = ((s32 (*)(u8 *, s32, s32, s32, s32))(*(s32 **)vm)[opcode >> 4])(vm, opcode & 0xF, (instruction >> 8) & 0xFF, (instruction >> 16) & 0xFF, (instruction >> 24) & 0xFF);
        if (status != 0) break;
        if (opcode == 1) break;
    }
    return status;
}
