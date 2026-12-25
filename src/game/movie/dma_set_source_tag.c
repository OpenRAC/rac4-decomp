/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

/* Writes one DMA source chain tag from a data address, a tag id and a quadword count. */
void dma_set_source_tag(s64 *tag, s64 address, s64 id, s64 qword_count) {
    *tag = (address << 0x20) | ((u64) (id << 0x20) >> 4) | ((u64) (qword_count << 0x20) >> 0x20);
}
