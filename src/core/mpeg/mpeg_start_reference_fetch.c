/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    int ref_buffer;
    int pad4;
    int ref_mb0[4];
    int ref_mb1[4];
    u8 pad28[0x12C - 0x28];
    int job_count;
    u8 pad130[0x140 - 0x130];
} Block;

typedef struct {
    u8 pad0[0x5A0];
    Block blk[2];
    int cur_buffer;
    u8 pad824[0x87C - 0x824];
    int buffer_type;
} Decoder;

extern u64 mpeg_reference_dma_chain[];
extern int disable_interrupts(void);
extern int enable_interrupts(void);

/* Builds a DMA chain tag from an address, a tag id and a quadword count. */
static inline u64 make_tag(u32 address, int id, int qwc)
{
    return ((u64)address << 32) | ((u64)id << 28) | (u64)qwc;
}

/* Builds a DMA chain that copies each queued pair of reference macroblocks into the scratchpad
   buffer and starts it on the to-scratchpad channel. Does nothing unless the work buffers are in
   scratchpad. */
void mpeg_start_reference_fetch(Decoder *dec)
{
    u64 *tag;
    int i;
    int job_count;
    int cur;
    int interrupts_were_on;

    if (dec->buffer_type == 0) {
        cur = dec->cur_buffer;
        job_count = dec->blk[cur].job_count;
        tag = (u64 *)(((u32)mpeg_reference_dma_chain & 0x0FFFFFFF) | 0x20000000);
        for (i = 0; i < job_count; i++) {
            tag[0] = make_tag(dec->blk[cur].ref_mb0[i] & 0x0FFFFFFF, 3, 0x30);
            tag[2] = make_tag(dec->blk[cur].ref_mb1[i] & 0x0FFFFFFF, i == job_count - 1 ? 0 : 3, 0x30);
            tag += 4;
        }
        interrupts_were_on = disable_interrupts();
        CpuSync();
        *(volatile u32 *)0x1000D480 = dec->blk[dec->cur_buffer].ref_buffer;
        *(volatile u32 *)0x1000D430 = (u32)mpeg_reference_dma_chain;
        *(volatile u32 *)0x1000D420 = 0;
        *(volatile u32 *)0x1000D400 = 0x105;
        if (interrupts_were_on) {
            enable_interrupts();
        }
    }
}
