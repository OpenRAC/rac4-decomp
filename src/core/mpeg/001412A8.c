/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern void func_00141140();
typedef struct {
    u8 pad0[0x828];
    s32 x828;
    u32 x82C;
    u8 pad830[0x850 - 0x830];
    u32 x850;
    u32 x854;
} Type1;
extern void func_00141108(Type1 *);

/* Skips to the next whole byte of the input. */
void func_001412A8(void *dec) {
    s32 pad_bits;
    func_00141108(dec);
    pad_bits = (-(*(volatile s32 *)0x10002020 & 7)) & 7;
    if (pad_bits != 0) {
        func_00141140(dec, pad_bits);
        return;
    }
}
