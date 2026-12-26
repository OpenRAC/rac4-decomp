/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef int Q_13A348 __attribute__((mode(TI)));
typedef struct {
    unsigned long sourcePage : 14;
    unsigned long pad14 : 2;
    unsigned long sourceWidth : 6;
    unsigned long pad22 : 2;
    unsigned long sourceFormat : 6;
    unsigned long pad30 : 2;
    unsigned long destinationPage : 14;
    unsigned long pad46 : 2;
    unsigned long destinationWidth : 6;
    unsigned long pad54 : 2;
    unsigned long destinationFormat : 6;
    unsigned long pad62 : 2;
} GsBitbltbuf;
typedef struct {
    unsigned long width : 12;
    unsigned long pad12 : 20;
    unsigned long height : 12;
    unsigned long pad44 : 20;
} GsTrxreg;
typedef struct {
    unsigned int vifCommands[4];
    unsigned long gifTag[2];
    GsBitbltbuf bitbltbuf;
    long bitbltbufaddr;
    unsigned long trxpos;
    long trxposaddr;
    GsTrxreg trxreg;
    long trxregaddr;
    unsigned long finish;
    long finishaddr;
    unsigned long trxdir;
    long trxdiraddr;
} StoreImage_13A348 __attribute__((aligned(16)));
extern char gs_store_image_dma_timeout_text[];
extern char gs_store_image_finish_timeout_text[];
extern char gs_store_image_receive_timeout_text[];
extern char str_sce_gs_exec_store_image_enough[];
extern Q_13A348 gs_store_image_restore_packet;

/* sce_gs_exec_store_image: Read the image described by packet into destination through VIF1.
 * Transfer bulk data by DMA and drain the remaining quadwords from the FIFO. Return zero or
 * -1 on timeout. */
int gs_exec_store_image(StoreImage_13A348 *packet, Q_13A348 *destination) {
    extern int gs_get_imr();
    extern void kprintf();
    extern u64 gs_put_imr();
    unsigned int polls = 0;
    int dmaWords = 0, fifoWords = 0, tailBytes = 0, discardWords = 0;
    int width, height, format, bytes, index, paddedSize;
    u64 savedMask;
    int paddedHeight;
    union {
        Q_13A348 quadword;
        unsigned char bytes[16];
    } tail;

    width = packet->trxreg.width;
    height = packet->trxreg.height;
    format = packet->bitbltbuf.sourceFormat;
    paddedHeight = 0;
    switch (format) {
        case 0x00:
        case 0x30:
            bytes = width * height * 4;
            tailBytes = bytes & 0xF;
            dmaWords = (bytes >> 4) & ~7u;
            fifoWords = (bytes >> 4) & 7;
            if (!tailBytes) {
                paddedHeight = height;
                discardWords = 0;
            } else {
                paddedHeight = (height + 3) & ~3;
                paddedSize = width * paddedHeight;
                discardWords = (paddedSize >> 2) - dmaWords - fifoWords - 1;
            }
            break;
        case 0x01:
        case 0x31:
            bytes = width * height * 3;
            tailBytes = bytes & 0xF;
            dmaWords = (bytes >> 4) & ~7u;
            fifoWords = (bytes >> 4) & 7;
            if (!tailBytes) {
                paddedHeight = height;
                discardWords = 0;
            } else {
                paddedHeight = (height + 15) & ~15;
                paddedSize = width * paddedHeight;
                paddedSize = ((paddedSize * 3) >> 4) - dmaWords;
                discardWords = paddedSize - fifoWords - 1;
            }
            break;
        case 0x02:
        case 0x0A:
        case 0x32:
        case 0x3A:
            bytes = width * height * 2;
            tailBytes = bytes & 0xF;
            fifoWords = (bytes >> 4) & 7;
            dmaWords = (bytes >> 4) & ~7u;
            if (!tailBytes) {
                paddedHeight = height;
                discardWords = 0;
            } else {
                paddedHeight = (height + 7) & ~7u;
                paddedSize = width * paddedHeight;
                discardWords = (paddedSize >> 3) - dmaWords - fifoWords - 1;
            }
            break;
        case 0x13:
        case 0x1B:
            bytes = width * height;
            tailBytes = bytes & 0xF;
            fifoWords = (bytes >> 4) & 7;
            dmaWords = (bytes >> 4) & ~7u;
            if (!tailBytes) {
                paddedHeight = height;
                discardWords = 0;
            } else {
                paddedHeight = (height + 7) & ~7u;
                paddedSize = width * paddedHeight;
                discardWords = (paddedSize >> 4) - dmaWords - fifoWords - 1;
            }
            break;
        case 0x14:
        case 0x24:
        case 0x2C:
            bytes = (width * height) >> 1;
            tailBytes = bytes & 0xF;
            fifoWords = (bytes >> 4) & 7;
            dmaWords = (bytes >> 4) & ~7u;
            if (!tailBytes) {
                paddedHeight = height;
                discardWords = 0;
            } else {
                paddedHeight = (height + 7) & ~7u;
                paddedSize = width * paddedHeight;
                discardWords = (paddedSize >> 5) - dmaWords - fifoWords - 1;
            }
            break;
    }

    if (tailBytes) {
        *(long *)((unsigned int)&packet->trxreg | 0x20000000) = (long)(int)packet->trxreg.width | ((long)paddedHeight << 32);
    }

    while (*(volatile int *)0x10009000 & 0x100) {
        if (polls++ > 0x1000000) {
            kprintf(gs_store_image_dma_timeout_text);
            return -1;
        }
    }

    savedMask = gs_put_imr(gs_get_imr() | 0x200);
    *(volatile long *)0x12001000 = 2;
    *(volatile int *)0x10009020 = 7;
    if (((unsigned int)packet & 0x70000000) == 0x70000000) {
        *(volatile int *)0x10009010 = ((unsigned int)packet & 0x0FFFFFFF) | 0x80000000;
    } else {
        *(volatile int *)0x10009010 = (unsigned int)packet & 0x0FFFFFFF;
    }
    *(volatile int *)0x10009000 = 0x101;
    while (*(volatile int *)0x10009000 & 0x100) {
        if (polls++ > 0x1000000) {
            kprintf(gs_store_image_dma_timeout_text);
            return -1;
        }
    }

    while (!(*(volatile long *)0x12001000 & 2)) {
        if (polls++ > 0x1000000) {
            kprintf(gs_store_image_finish_timeout_text);
            *(volatile Q_13A348 *)0x10005000 = gs_store_image_restore_packet;
            return -1;
        }
    }

    *(volatile int *)0x10003C00 = 0x800000;
    *(volatile long *)0x12001040 = 1;

    /* DMA handles multiples of eight quadwords. Read smaller groups from the FIFO below. */
    if (dmaWords) {
        *(volatile int *)0x10009020 = dmaWords;
        if (((unsigned int)destination & 0x70000000) == 0x70000000) {
            *(volatile int *)0x10009010 = ((unsigned int)destination & 0x0FFFFFFF) | 0x80000000;
        } else {
            *(volatile int *)0x10009010 = (unsigned int)destination & 0x0FFFFFFF;
        }
        *(volatile int *)0x10009000 = 0x100;
        while (*(volatile int *)0x10009000 & 0x100) {
            if (polls++ > 0x1000000) {
                kprintf(gs_store_image_receive_timeout_text);
                *(volatile long *)0x12001000 = 0x100;
                *(volatile long *)0x12001040 = 0;
                *(volatile int *)0x10003000 = 1;
                *(volatile int *)0x10003C10 = 1;
                return -1;
            }
        }
    }

    for (index = 0; index < fifoWords; index++) {
        while (!(*(volatile int *)0x10003C00 & 0x1F000000)) {
            if (polls++ > 0x1000000) {
                kprintf(str_sce_gs_exec_store_image_enough);
                *(volatile long *)0x12001000 = 0x100;
                *(volatile long *)0x12001040 = 0;
                *(volatile int *)0x10003000 = 1;
                *(volatile int *)0x10003C10 = 1;
                return -1;
            }
        }
        destination[dmaWords + index] = *(volatile Q_13A348 *)0x10005000;
    }

    if (tailBytes) {
        while (!(*(volatile int *)0x10003C00 & 0x1F000000)) {
            if (polls++ > 0x1000000) {
                kprintf(str_sce_gs_exec_store_image_enough);
                *(volatile long *)0x12001000 = 0x100;
                *(volatile long *)0x12001040 = 0;
                *(volatile int *)0x10003000 = 1;
                *(volatile int *)0x10003C10 = 1;
                return -1;
            }
        }
        tail.quadword = *(volatile Q_13A348 *)0x10005000;
        for (index = 0; index < tailBytes; index++) {
            ((unsigned char *)&destination[dmaWords + fifoWords])[index] = tail.bytes[index];
        }
        /* Drain padding from the extended rectangle without writing past the caller's buffer. */
        for (index = 0; index < discardWords; index++) {
            while (!(*(volatile int *)0x10003C00 & 0x1F000000)) {
                if (polls++ > 0x1000000) {
                    kprintf(str_sce_gs_exec_store_image_enough);
                    *(volatile long *)0x12001000 = 0x100;
                    *(volatile long *)0x12001040 = 0;
                    *(volatile int *)0x10003000 = 1;
                    *(volatile int *)0x10003C10 = 1;
                    return -1;
                }
            }
            tail.quadword = *(volatile Q_13A348 *)0x10005000;
        }
    }

    *(volatile int *)0x10003C00 = 0;
    *(volatile long *)0x12001040 = 0;
    gs_put_imr(savedMask);
    {
        Q_13A348 restorePacket = gs_store_image_restore_packet;
        *(volatile long *)0x12001000 = 2;
        *(volatile Q_13A348 *)0x10005000 = restorePacket;
    }
    return 0;
}
