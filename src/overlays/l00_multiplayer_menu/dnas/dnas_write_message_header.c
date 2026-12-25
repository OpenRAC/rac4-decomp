/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_004F0220(s32);
s32 func_L00_004F08A0(s32);
s32 func_L00_005131E0(s32, s32, s32);

/* Writes a 0x28-byte message header at the destination and returns its size. */
s32 dnas_write_message_header(s32 op, s32 request_value, s32 out) {
    func_L00_004F08A0(out);
    func_L00_005131E0(op, request_value, out);
    func_L00_004F0220(out + 4);
    return 0x28;
}
