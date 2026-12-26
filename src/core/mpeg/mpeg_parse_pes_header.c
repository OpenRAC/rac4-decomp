/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/boot_elf/core/137450.c (func_00137CC8). */
/* MPEG-2 program stream: parse one PES packet header from the bit reader bs into out
   (Sony libmpeg, built with ee-gcc 2.9-ee-991111). */
typedef struct {
    unsigned long buf;   /* 0x00 */
    unsigned long pos;   /* 0x08: bit position */
    u8 *base;            /* 0x10 */
    u8 *ptr;             /* 0x14 */
    s32 cnt;             /* 0x18 */
    u8 *top;             /* 0x1C */
    u8 *end;             /* 0x20 */
    s32 size;            /* 0x24 */
} MpegBitReader;

typedef struct {
    unsigned long id;    /* 0x00 */
    u32 len;             /* 0x08 */
    u32 scr;             /* 0x0C */
    unsigned long pts;   /* 0x10 */
    unsigned long dts;   /* 0x18 */
    u32 datapos;         /* 0x20 */
    s32 datalen;         /* 0x24 */
    u32 pktpos;          /* 0x28 */
} MpegPacket;

typedef struct { u8 b[16]; } T16_137CC8;
extern const T16_137CC8 mpeg_pack_field_bit_counts;
extern char str_pack_header_field_flag_needs_to[];

/* Refill the 64-bit `bit` buffer a byte at a time from the ring buffer. */
static __inline__ void fill_137CC8(MpegBitReader *bs) {
    while (bs->cnt < 57) {
        bs->buf |= (unsigned long)*bs->ptr++ << (56 - bs->cnt);
        if (bs->ptr >= bs->end) bs->ptr = bs->top;
        bs->cnt += 8;
    }
}

static __inline__ u32 getbits_137CC8(MpegBitReader *bs, s32 n) {
    u32 v;
    v = bs->buf >> (64 - n);
    bs->buf <<= n;
    bs->cnt -= n;
    fill_137CC8(bs);
    bs->pos += n;
    return v;
}

static __inline__ void skipbits_137CC8(MpegBitReader *bs, s32 n) {
    bs->buf <<= n;
    bs->cnt -= n;
    fill_137CC8(bs);
    bs->pos += n;
}

static __inline__ void seek_137CC8(MpegBitReader *bs, s32 n) {
    bs->buf = 0;
    bs->cnt = 0;
    bs->pos += n * 8;
    bs->ptr = bs->base + (s32)(bs->pos >> 3);
    if (bs->ptr >= bs->end) bs->ptr -= bs->size;
    skipbits_137CC8(bs, 0);
}

/* Parses one PES packet from the stream: id, time stamps and payload position and length, then
   moves past the payload. Returns 0 for the unsupported pack header field. */
s32 mpeg_parse_pes_header(void *decoder, MpegBitReader *stream, MpegPacket *packet) {
    T16_137CC8 tbl = mpeg_pack_field_bit_counts;
    u32 v;
    u32 ptsdts, escr, flags, ext, hlen;
    s32 start;
    s32 len;

    packet->pktpos = stream->pos;
    skipbits_137CC8(stream, 24);
    packet->id = (unsigned long)getbits_137CC8(stream, 8) << 32;
    v = getbits_137CC8(stream, 16);
    packet->len = v;
    packet->dts = -1;
    packet->pts = -1;
    if (packet->id != 0xBC00000000 && packet->id != 0xBE00000000 && packet->id != 0xBF00000000
        && packet->id != 0xF000000000 && packet->id != 0xF100000000 && packet->id != 0xFF00000000
        && packet->id != 0xF200000000 && packet->id != 0xF800000000) {
        skipbits_137CC8(stream, 2);
        v = getbits_137CC8(stream, 2);
        packet->scr = v;
        skipbits_137CC8(stream, 4);
        ptsdts = getbits_137CC8(stream, 2);
        escr = getbits_137CC8(stream, 1);
        flags = getbits_137CC8(stream, 4);
        ext = getbits_137CC8(stream, 1);
        hlen = getbits_137CC8(stream, 8);
        start = stream->pos;
        if (ptsdts & 2) {
            u32 a, b, c, lo;
            skipbits_137CC8(stream, 4);
            a = getbits_137CC8(stream, 3);
            skipbits_137CC8(stream, 1);
            b = getbits_137CC8(stream, 15);
            skipbits_137CC8(stream, 1);
            c = getbits_137CC8(stream, 15);
            skipbits_137CC8(stream, 1);
            lo = (a << 30) | (b << 15) | c;
            packet->pts = (((unsigned long)(a >> 2)) << 32) | lo;
        }
        if (ptsdts == 3) {
            u32 a, b, c, lo;
            skipbits_137CC8(stream, 4);
            a = getbits_137CC8(stream, 3);
            skipbits_137CC8(stream, 1);
            b = getbits_137CC8(stream, 15);
            skipbits_137CC8(stream, 1);
            c = getbits_137CC8(stream, 15);
            skipbits_137CC8(stream, 1);
            lo = (a << 30) | (b << 15) | c;
            packet->dts = (((unsigned long)(a >> 2)) << 32) | lo;
        }
        if (escr == 1) {
            skipbits_137CC8(stream, 48);
        }
        if (flags) {
            s32 n = tbl.b[flags];
            skipbits_137CC8(stream, n);
        }
        if (ext == 1) {
            u32 priv, pack, seq, pstd, ext2;
            priv = getbits_137CC8(stream, 1);
            pack = getbits_137CC8(stream, 1);
            seq = getbits_137CC8(stream, 1);
            pstd = getbits_137CC8(stream, 1);
            skipbits_137CC8(stream, 3);
            ext2 = getbits_137CC8(stream, 1);
            if (priv == 1) {
                skipbits_137CC8(stream, 48);
                skipbits_137CC8(stream, 48);
                skipbits_137CC8(stream, 32);
            }
            if (pack == 1) {
                mpeg_error(decoder, str_pack_header_field_flag_needs_to);
                return 0;
            }
            if (seq == 1) {
                skipbits_137CC8(stream, 16);
            }
            if (pstd == 1) {
                skipbits_137CC8(stream, 16);
            }
            if (ext2 == 1) {
                u32 n, i;
                skipbits_137CC8(stream, 1);
                n = getbits_137CC8(stream, 7);
                for (i = 0; i < n; i++) {
                    skipbits_137CC8(stream, 8);
                }
            }
        }
        {
            s32 k = hlen - (s32)((stream->pos - start) >> 3);
            if (k) {
                seek_137CC8(stream, k);
            }
        }
        len = packet->len - hlen - 3;
        packet->datalen = len;
        packet->datapos = stream->pos;
        if (packet->id == 0xBD00000000) {
            packet->id |= getbits_137CC8(stream, 32);
            len -= 4;
        }
        if (len) {
            seek_137CC8(stream, len);
        }
    } else if (packet->id == 0xBC00000000 || packet->id == 0xBF00000000 || packet->id == 0xF000000000
               || packet->id == 0xF100000000 || packet->id == 0xFF00000000 || packet->id == 0xF200000000
               || packet->id == 0xF800000000) {
        s32 n = packet->len;
        if (packet->id == 0xBF00000000) {
            packet->id |= getbits_137CC8(stream, 32);
            n -= 4;
        }
        if (n) {
            seek_137CC8(stream, n);
        }
    } else if (packet->id == 0xBE00000000) {
        s32 n = packet->len;
        if (n) {
            seek_137CC8(stream, n);
        }
    }
    return 1;
}
