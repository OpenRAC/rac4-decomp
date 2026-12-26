/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x828];
    s32 refill_needed;
    s32 last_command;
    u8 pad830[0x848 - 0x830];
    s32 next_bits;
    s32 bits_valid;
} MpegDecoder;

extern void mpeg_bits_wait_ipu();
extern long mpeg_ipu_wait_result();

static __inline__ void send(MpegDecoder *p, u32 cmd)
{
    u32 m;

    *(volatile u32 *)0x10002000 = cmd;
    m = cmd & 0xF0000000;
    p->last_command = m;
    if (m == 0x20000000 || m == 0x30000000 || m == 0x40000000) {
        p->refill_needed = 0;
    } else {
        p->refill_needed = 1;
    }
}

/* Returns the next count bits of the video stream and advances past them. */
u32 mpeg_get_bits(MpegDecoder *decoder, s32 count)
{
    u32 bits;

    mpeg_bits_wait_ipu(decoder);
    if (decoder->refill_needed != 0 || decoder->bits_valid < count) {
        send(decoder, 0x40000000);
        decoder->next_bits = mpeg_ipu_wait_result(decoder);
    }
    bits = (u32)decoder->next_bits >> (0x20 - count);
    decoder->bits_valid = 0x20;
    send(decoder, count | 0x40000000);
    decoder->next_bits = mpeg_ipu_wait_result(decoder);
    return bits;
}
