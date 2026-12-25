/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void func_0013EFD8();
typedef struct {
    u8 pad0[0x82C];
    s32 last_command;
    u8 pad830[0x868 - 0x830];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 aborted;
} Type1;
extern long mpeg_ipu_wait_result(Type1 *dec);

/* Skips bits in the video decoder's input and keeps the next 32 bits. */
void func_0013EF40(u8 *dec, s32 bit_count) {
    s32 command_type;
    func_0013EFD8(dec, bit_count);
    bit_count = bit_count | 0x40000000;
    *(volatile u32 *)0x10002000 = bit_count;
    command_type = bit_count & 0xF0000000;
    *(s32 *)(dec + 0x82C) = command_type;
    if (command_type == 0x20000000 || command_type == 0x30000000 || command_type == 0x40000000) {
        *(s32 *)(dec + 0x828) = 0;
    } else {
        *(s32 *)(dec + 0x828) = 1;
    }
    {
        long result = mpeg_ipu_wait_result(dec);
        *(s32 *)(dec + 0x848) = (s32)result;
        *(s32 *)(dec + 0x84C) = 0x20;
    }
}
