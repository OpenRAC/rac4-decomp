/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void mpeg_header_skip_bits();
typedef struct {
    u8 pad0[0x828];
    s32 refill_needed;
    u32 last_command;
    u8 pad830[0x850 - 0x830];
    u32 load_intra_matrix;
    u32 load_non_intra_matrix;
} MpegDecoder;
extern void mpeg_header_wait_ipu(MpegDecoder *);

/* Skips to the next whole byte of the input. */
void mpeg_byte_align(void *dec) {
    s32 pad_bits;
    mpeg_header_wait_ipu(dec);
    pad_bits = (-(*(volatile s32 *)0x10002020 & 7)) & 7;
    if (pad_bits != 0) {
        mpeg_header_skip_bits(dec, pad_bits);
        return;
    }
}
