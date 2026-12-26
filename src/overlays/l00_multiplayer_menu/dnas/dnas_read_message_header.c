/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004D8F00 */

extern s32 dnas_check_header_magic(s32);
extern s32 dnas_check_reply_type(s32, s32, s32);
extern void dnas_save_server_token(s32);
extern s32 dnas_check_server_token(s32);
extern u32 dnas_swap_u32_mp_menu(u32);

/* Validates a reply's message header, sets a flag when the second check returns 0, and outputs
   the payload length. Returns 0x28, or -0x6A. */
s32 dnas_read_message_header(s32 op, s32 arg1, u32 *length_out, s32 header, s32 *flag_out) {
    s32 result;

    if (dnas_check_header_magic(header) < 0) {
        return -0x6A;
    }
    result = dnas_check_reply_type(op, arg1, header);
    if (result < 0) {
        return -0x6A;
    }
    if (result == 0) {
        *flag_out = 1;
    }
    if (op == 5) {
        dnas_save_server_token(header + 4);
    } else if (dnas_check_server_token(header) < 0) {
        return -0x6A;
    }
    *length_out = dnas_swap_u32_mp_menu(*(u32 *)(header + 0x24));
    return 0x28;
}
