/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

typedef struct {
    u64 buf;
    u64 pos;
    u32 base;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} MpegPackBits;
typedef struct {
    u32 clockExtension;
    u32 scr;
    u32 scr_hi;
    u32 hasSystemHeader;
} MpegPackHeader;
typedef struct {
    unsigned long buf;   /* 0x00 */
    unsigned long pos;   /* 0x08: bit position */
    u8 *base;            /* 0x10 */
    u8 *ptr;             /* 0x14 */
    s32 validBits;             /* 0x18 */
    u8 *top;             /* 0x1C */
    u8 *end;             /* 0x20 */
    s32 size;            /* 0x24 */
} MpegPacketBits;
typedef struct {
    unsigned long id;    /* 0x00 */
    u32 len;             /* 0x08 */
    u32 scrambling;             /* 0x0C */
    unsigned long pts;   /* 0x10 */
    unsigned long dts;   /* 0x18 */
    u32 datapos;         /* 0x20 */
    s32 datalen;         /* 0x24 */
    u32 pktpos;          /* 0x28 */
} MpegPacket;
typedef struct {
    u64 id;
    u64 mask;
    s32 (*func)(void *mp, void *cbstr, s32 data);
    s32 data;
    void *gp;
    u32 pad;
} MpegStreamHandler;
typedef struct {
    u8 pad0[0x60];
    MpegStreamHandler *tbl;
    s32 handlerCount;
} MpegDemuxState;
typedef struct {
    u8 pad0[0x40];
    MpegDemuxState *sys;
} MpegHandle;
typedef struct {
    u64 buf;   /* 0x00 */
    u64 pos;   /* 0x08: bit position */
    u8 *base;  /* 0x10 */
    u8 *ptr;   /* 0x14 */
    s32 validBits;   /* 0x18 */
    u8 *top;   /* 0x1C */
    u8 *end;   /* 0x20 */
    s32 size;  /* 0x24 */
} MpegDemuxBits;
typedef struct {
    u64 id;       /* 0x00 */
    u32 len;      /* 0x08 */
    u32 scrambling;      /* 0x0C */
    u64 pts;      /* 0x10 */
    u64 dts;      /* 0x18 */
    s32 datapos;  /* 0x20 */
    s32 datalen;  /* 0x24 */
    s32 pktpos;   /* 0x28 */
    s32 pad2C;
} MpegDemuxPacket;
typedef struct {
    s32 pack[6];
    MpegDemuxPacket pes;
} MpegPack;
typedef struct {
    s32 type;
    u8 *header;
    u8 *data;
    s32 len;
    u64 pts;
    u64 dts;
} MpegStreamEvent;
extern s32 mpeg_parse_pack_header(MpegPackBits *, MpegPackHeader *);
extern s32 mpeg_parse_pes_header(void *, MpegPacketBits *, MpegPacket *);
static __inline__ void fill_139A70(MpegDemuxBits *bs) {
    while (bs->validBits < 57) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->validBits);
        if (bs->ptr >= bs->end) bs->ptr = bs->top;
        bs->validBits += 8;
    }
}
static __inline__ void init_139A70(MpegDemuxBits *bs, u8 *start, u8 *bufstart, s32 bufsize) {
    bs->size = bufsize;
    bs->base = start;
    bs->ptr = start;
    bs->pos = 0;
    bs->top = bufstart;
    bs->end = bufstart + bufsize;
    bs->buf = 0;
    bs->validBits = 0;
    fill_139A70(bs);
    bs->pos = 0;
}
static __inline__ u32 show_139A70(MpegDemuxBits *bs, s32 count) {
    return bs->buf >> (64 - count);
}
static __inline__ u8 *pointer_139A70(MpegDemuxBits *bs, s32 bitPosition) {
    u8 *address = bs->base + (bitPosition >> 3);
    if (address >= bs->end) address -= bs->size;
    return address;
}

/* Parses program stream packets from `start` in a ring buffer and passes each to the handler
   registered for its stream. Returns the number of bytes accepted. */
/* mpeg_demux_pss_ring: Dispatch complete packets from start to registered streams on mp. Limit
 * reads to available_bytes in the ring at bufstart of length bufsize. Return bytes accepted by
 * callbacks. */
s32 mpeg_demux_pss_ring(MpegHandle *mpeg, u8 *start, s32 available_bytes, u8 *bufstart, s32 bufsize) {
    MpegDemuxBits bs;
    MpegPack hdr;
    MpegDemuxBits *bitstream;
    MpegPack *pss_header;
    MpegStreamEvent cb;
    s32 (*fallback)(void *, void *, s32) = 0;
    s32 fallbackData = 0;
    MpegStreamHandler *tbl;
    s32 consumed_bytes;
    void *fallbackGp;
    s32 i;
    s32 keepReading;
    MpegDemuxState *sys;

    /* Retail stores consumed_bytes and fallbackGp among the initial reader stores.
     * sched1 pairs constant loads and stores in source order. Initialize consumed_bytes
     * before reader setup so the store stays ahead of the refill loop. */
    keepReading = 1;
    consumed_bytes = 0;
    pss_header = &hdr;
    fallbackGp = 0;
    sys = mpeg->sys;
    tbl = sys->tbl;
    init_139A70(&bs, start, bufstart, bufsize);
    bitstream = &bs;
    i = 0;
    /* Testing handlerCount against zero lets combine keep the REG_EQUAL note on i = 0.
     * Then local-alloc doubles i's live length and global-alloc gives pss_header $s2
     * before i, as in retail. */
    if (sys->handlerCount > 0) {
        do {
            /* Save the wildcard handler for packets with no explicit match. */
            if (tbl[i].id == 0xBDFF000000ULL) {
                fallback = tbl[i].func;
                fallbackData = tbl[i].data;
                fallbackGp = tbl[i].gp;
            }
            if (fallback != 0) {
                break;
            }
            i++;
        } while (i < sys->handlerCount);
    }
    for (;;) {
        if (show_139A70(bitstream, 32) == 0x1BA) {
            mpeg_parse_pack_header(bitstream, pss_header);
        }
        while (show_139A70(bitstream, 24) == 1 && show_139A70(bitstream, 32) != 0x1BA &&
               show_139A70(bitstream, 32) != 0x1B9 && (s32)bitstream->pos < available_bytes * 8 && keepReading) {
            mpeg_parse_pes_header(sys, bitstream, &pss_header->pes);
            if ((s32)bitstream->pos > available_bytes * 8) {
                continue;
            }
            for (i = 0; i < sys->handlerCount; i++) {
                if (tbl[i].id == (pss_header->pes.id & tbl[i].mask)) {
                    /* headerpos local to each block: one function-wide pseudo would be a global
                     * allocno preferring $v1, and the header pointer would follow it ($a0 in retail). */
                    void *gp;
                    s32 headerpos = pss_header->pes.pktpos;
                    cb.type = 6;
                    cb.header = pointer_139A70(bitstream, headerpos);
                    cb.data = pointer_139A70(bitstream, pss_header->pes.datapos);
                    cb.len = pss_header->pes.datalen;
                    cb.pts = pss_header->pes.pts;
                    cb.dts = pss_header->pes.dts;
                    gp = CpuSwapGp(tbl[i].gp);
                    keepReading = tbl[i].func(mpeg, &cb, tbl[i].data);
                    CpuSwapGp(gp);
                    break;
                }
            }
            if (i == sys->handlerCount && fallback != 0) {
                void *gp;
                s32 headerpos = pss_header->pes.pktpos;
                cb.type = 6;
                cb.header = pointer_139A70(bitstream, headerpos);
                cb.data = pointer_139A70(bitstream, pss_header->pes.datapos);
                cb.len = pss_header->pes.datalen;
                cb.pts = pss_header->pes.pts;
                cb.dts = pss_header->pes.dts;
                gp = CpuSwapGp(fallbackGp);
                keepReading = fallback(mpeg, &cb, fallbackData);
                CpuSwapGp(gp);
            }
            if (keepReading) {
                consumed_bytes = bitstream->pos >> 3;
            }
        }
        if ((s32)bitstream->pos > available_bytes * 8 || show_139A70(bitstream, 32) != 0x1BA) {
            break;
        }
    }
    return consumed_bytes;
}
