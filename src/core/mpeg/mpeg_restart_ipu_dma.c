/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct Mpeg Mpeg;
struct Mpeg {
    char _p0[0x40];
    s32 decoder;
};

s32 sce_ipu_restart_dma(s32);

/* Restarts the IPU DMA from the state saved in the decoder. Returns 1. */
s32 mpeg_restart_ipu_dma(Mpeg *mpeg) {
    sce_ipu_restart_dma(mpeg->decoder + 0x68);
    return 1;
}
