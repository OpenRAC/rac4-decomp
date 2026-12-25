/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B0AE0 (NTSC-U func_003B0940, commit 403f30a9) */
#include "common.h"

extern void func_00126E20();
extern s32 func_00126F60();
extern s32 func_00126F40();
extern void func_00159818();
/* Sends a block to the decoder's sound buffer over SIF DMA, waits for the transfer and then
   issues a sound command for it. */
void func_004EFD88(u8 *decoder, s32 source, s32 size, s32 c) {
    s32 transfer[4];
    s32 transfer_id;
    func_00126E20(0);
    transfer[0] = source;
    transfer[1] = *(s32 *)(decoder + 0x48);
    transfer[2] = size;
    transfer[3] = 0;
    do {
        transfer_id = func_00126F60(transfer, 1);
    } while (transfer_id == 0);
    do {
    } while (func_00126F40(transfer_id) >= 0);
    func_00159818(size, c);
}
