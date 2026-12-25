/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004D8F00 */

extern s32 func_L00_005149C0(s32);
extern s32 func_L00_00514AB0(s32, s32, s32);
extern void func_L00_004F0320(s32);
extern s32 func_L00_00514C10(s32);
extern u32 func_L00_004F1710(u32);

/* Validates a reply's message header, sets a flag when the second check returns 0, and outputs
   the payload length. Returns 0x28, or -0x6A. */
s32 dnas_read_message_header(s32 op, s32 arg1, u32 *length_out, s32 header, s32 *flag_out) {
    s32 result;

    if (func_L00_005149C0(header) < 0) {
        return -0x6A;
    }
    result = func_L00_00514AB0(op, arg1, header);
    if (result < 0) {
        return -0x6A;
    }
    if (result == 0) {
        *flag_out = 1;
    }
    if (op == 5) {
        func_L00_004F0320(header + 4);
    } else if (func_L00_00514C10(header) < 0) {
        return -0x6A;
    }
    *length_out = func_L00_004F1710(*(u32 *)(header + 0x24));
    return 0x28;
}
