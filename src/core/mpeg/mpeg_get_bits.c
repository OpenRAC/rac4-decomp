/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x828];
    s32 f828;
    s32 f82C;
    u8 pad830[0x848 - 0x830];
    s32 f848;
    s32 f84C;
} MpegDecoder;

extern void func_0013EFD8();
extern long mpeg_ipu_wait_result();

static __inline__ void send(MpegDecoder *p, u32 cmd)
{
    u32 m;

    *(volatile u32 *)0x10002000 = cmd;
    m = cmd & 0xF0000000;
    p->f82C = m;
    if (m == 0x20000000 || m == 0x30000000 || m == 0x40000000) {
        p->f828 = 0;
    } else {
        p->f828 = 1;
    }
}

/* Returns the next count bits of the video stream and advances past them. */
u32 mpeg_get_bits(MpegDecoder *decoder, s32 count)
{
    u32 bits;

    func_0013EFD8(decoder);
    if (decoder->f828 != 0 || decoder->f84C < count) {
        send(decoder, 0x40000000);
        decoder->f848 = mpeg_ipu_wait_result(decoder);
    }
    bits = (u32)decoder->f848 >> (0x20 - count);
    decoder->f84C = 0x20;
    send(decoder, count | 0x40000000);
    decoder->f848 = mpeg_ipu_wait_result(decoder);
    return bits;
}
