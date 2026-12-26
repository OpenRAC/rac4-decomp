#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 dma_channel_bases[];

/* Bounds-checked lookup of a ten-entry table; zero outside the range. */
s32 sce_dma_get_chan(u32 a0) {
    if (a0 > 9) {
        return 0;
    }
    return dma_channel_bases[a0];
}
