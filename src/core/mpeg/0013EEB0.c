/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void func_0013EFD8();
typedef struct {
    u8 pad0[0x12C];
    s32 error;            
    u8 pad130[0x828 - 0x130];
    s32 refill_needed;   
    s32 last_command;    
    u8 pad830[0x848 - 0x830];
    s32 next_bits;       
    s32 bits_valid;      
    u8 pad850[0x858 - 0x850];
    s32 is_mpeg2;            
} S_132428;
typedef struct {
    u8 pad0[0x82C];
    s32 last_command;
    u8 pad830[0x868 - 0x830];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 aborted;
} S_132708;
extern long mpeg_ipu_wait_result(S_132708 *dec);

/* The next n bits of the stream; fills the bit buffer from the image unit first when too few are left. */
s32 func_0013EEB0(S_132428 *dec, s32 n) {
    u8 *bytes;
    long result;
    bytes = (u8 *)dec;
    if (*(s32 *)(bytes + 0x828) != 0 || *(s32 *)(bytes + 0x84C) < n) {
        func_0013EFD8(bytes);
        *(volatile s32 *)0x10002000 = 0x40000000;
        *(s32 *)(bytes + 0x828) = 0;
        *(s32 *)(bytes + 0x82C) = 0x40000000;
        result = mpeg_ipu_wait_result(bytes);
        *(s32 *)(bytes + 0x848) = (s32)result;
        *(s32 *)(bytes + 0x84C) = 0x20;
    }
    return (s32)((u32)*(s32 *)(bytes + 0x848) >> (-n));
}
