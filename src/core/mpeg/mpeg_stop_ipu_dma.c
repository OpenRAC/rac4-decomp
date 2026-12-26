/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct Mpeg Mpeg;
struct Mpeg {
    char _p0[0x40];
    s32 decoder;
};

s32 sce_ipu_stop_dma(s32);

/* Stops the IPU DMA, saving its state in the decoder. Returns 1. */
s32 mpeg_stop_ipu_dma(Mpeg *mpeg) {
    sce_ipu_stop_dma(mpeg->decoder + 0x68);
    return 1;
}
