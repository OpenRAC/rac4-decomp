/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/boot_elf/core/12EDD0.c (func_0012EFA0). */
typedef struct { u32 f0; s32 *request_block; u8 *iop_buffer; s32 dma_id; u8 pad10[0xC]; } PadSlot;
typedef struct { PadSlot s[4]; } PadPort;
typedef struct { u32 src; u32 dest; s32 size; s32 attr; } SifDmaDescriptor;
extern PadPort pad_port_states[];
extern s32 pad_debug_messages_enabled;
extern char str_libpad_sce_sif_set_dma_faild[];

/* Sends the pending command block of a port and slot to the IOP by DMA, using the two buffers in
   turn. Returns 0 if the previous transfer is still running or the DMA cannot start. */
s32 pad_send_request(s32 port, s32 slot) {
    extern s32 sif_dma_status(s32);
    extern void dcache_sync_range(void *, void *);
    extern s32 sif_set_dma();
    SifDmaDescriptor dmat[16];
    s32 *request;
    s32 sequence;
    s32 dma_id;
    u8 *dest;
    request = pad_port_states[port].s[slot].request_block;
    if (pad_port_states[port].s[slot].dma_id != 0) {
        if (sif_dma_status(pad_port_states[port].s[slot].dma_id) >= 0) {
            if (pad_debug_messages_enabled != 0) {
                kprintf(str_libpad_sce_sif_set_dma_faild);
            }
            return 0;
        }
    }
    sequence = *request + 1;
    dest = pad_port_states[port].s[slot].iop_buffer;
    *request = sequence;
    dest += (sequence & 1) << 5;
    dcache_sync_range(request, (u8 *)request + 0x1F);
    dmat[0].dest = (u32)dest;
    dmat[0].src = (u32)request;
    dmat[0].size = 0x20;
    dmat[0].attr = 0;
    dma_id = sif_set_dma(dmat, 1);
    if (dma_id == 0) {
        if (pad_debug_messages_enabled != 0) {
            kprintf(str_libpad_sce_sif_set_dma_faild);
        }
        return 0;
    }
    pad_port_states[port].s[slot].dma_id = dma_id;
    return 1;
}
