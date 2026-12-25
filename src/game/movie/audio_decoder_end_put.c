/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B06A0 (NTSC-U func_003B0500, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

/* Commits size bytes written to the decoder: the first 40 bytes are the header, the rest
   advances the ring write position. */
void audio_decoder_end_put(void *decoder, s32 size) {
    s32 header_left;
    s32 header_bytes;
    s32 header_count;
    s32 new_header_count;
    s32 remaining;

    remaining = size;
    if ((*(s32 *)((u8 *)decoder + 0)) == 0) {
        if ((*(s32 *)((u8 *)decoder + 4)) != 4) {
            header_count = (*(s32 *)((u8 *)decoder + 0x30));
            header_left = 0x28 - header_count;
            header_bytes = (header_left >= remaining) ? remaining : header_left;
            new_header_count = header_count + header_bytes;
            (*(s32 *)((u8 *)decoder + 0x30)) = new_header_count;
            if (new_header_count >= 0x28) {
                (*(s32 *)((u8 *)decoder + 0)) = 1;
            }
            remaining -= header_bytes;
        } else {
            (*(s32 *)((u8 *)decoder + 0)) = 1;
        }
    }
    if ((*(s32 *)((u8 *)decoder + 4)) == 3) {
        (*(s32 *)((u8 *)decoder + 0x40)) = ((*(s32 *)((u8 *)decoder + 0x40)) / 256) * 256;
    }
    (*(s32 *)((u8 *)decoder + 0x3C)) = (*(s32 *)((u8 *)decoder + 0x3C)) + remaining;
    (*(s32 *)((u8 *)decoder + 0x44)) = (*(s32 *)((u8 *)decoder + 0x44)) + remaining;
    (*(s32 *)((u8 *)decoder + 0x38)) = ((*(s32 *)((u8 *)decoder + 0x38)) + remaining) % (*(s32 *)((u8 *)decoder + 0x40));
}
