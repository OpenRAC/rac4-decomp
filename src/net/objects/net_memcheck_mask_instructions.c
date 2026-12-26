/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Clears the operand fields of each MIPS instruction word in a buffer of size bytes, keeping only the fields selected by its opcode. */
s32 net_memcheck_mask_instructions(u32 *p, s32 size) {
    u32 *end = (u32 *)((u8 *)p + size);

    for (; p < end; p++) {
        u32 w = *p;
        switch (w >> 26) {
        case 0:
        case 2:
        case 3:
            /* SPECIAL, J, JAL: keep the opcode only */
            *p = w & 0xFC000000;
            break;
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
        case 16:
        case 17:
        case 18:
        case 19:
            /* REGIMM, branches and coprocessor ops: left unchanged */
            break;
        default:
            /* immediate ops and the rest: keep opcode and registers, drop the immediate */
            *p = w & 0xFFFF0000;
            break;
        }
    }
    return 0;
}
