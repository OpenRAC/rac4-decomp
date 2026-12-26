/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B0AE0 (NTSC-U func_003B0940, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void flush_cache();
extern s32 sif_set_dma();
extern s32 sif_dma_status();
extern void snd_send_sync_command_5a();
/* Sends a block to the decoder's sound buffer over SIF DMA, waits for the transfer and then
   issues a sound command for it. */
void audio_decoder_send_block(u8 *decoder, s32 source, s32 size, s32 c) {
    s32 transfer[4];
    s32 transfer_id;
    flush_cache(0);
    transfer[0] = source;
    transfer[1] = *(s32 *)(decoder + 0x48);
    transfer[2] = size;
    transfer[3] = 0;
    do {
        transfer_id = sif_set_dma(transfer, 1);
    } while (transfer_id == 0);
    do {
    } while (sif_dma_status(transfer_id) >= 0);
    snd_send_sync_command_5a(size, c);
}
