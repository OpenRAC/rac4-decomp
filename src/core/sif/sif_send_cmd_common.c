/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121C38 (NTSC-U func_00121C38, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u32 f0 : 8;
    u32 f0_8 : 24;
    void *f4;
    s32 f8;
    u32 fC;
} SifCmdHeader;

typedef struct {
    u32 source;
    u32 destination;
    s32 size;
    s32 attribute;
} SifDmaTransfer;

extern void *sif_cmd_iop_buffer_address;
extern void sif_write_back_dcache(void *, s32);
extern s32 sif_set_dma_interrupt(SifDmaTransfer *, s32);
extern s32 sif_set_dma(SifDmaTransfer *, s32);

/* Sends a SIF command packet (16 to 112 bytes) with optional extra data by DMA; mode bit 0 uses
   the interrupt-context call and bit 2 writes back the extra data's cache. Returns the DMA id,
   or 0 on a bad size. */
s32 sif_send_cmd_common(s32 command, s32 mode, SifCmdHeader *packet, s32 packet_size, s32 extra, s32 remote_address, s32 extra_size)
{
    SifDmaTransfer transfers[2];
    s32 transfer_count;

    if ((u32)(packet_size - 16) > 0x60) {
        return 0;
    }
    transfer_count = 0;
    if (extra_size > 0) {
        transfer_count = 1;
        transfers[0].source = (u32)extra;
        transfers[0].destination = (u32)remote_address;
        transfers[0].size = extra_size;
        transfers[0].attribute = 0;
        packet->f4 = (void *)remote_address;
        packet->f0_8 = extra_size;
        if (mode & 4) {
            sif_write_back_dcache((void *)extra, extra_size);
        }
    } else {
        packet->f0_8 = 0;
        packet->f4 = 0;
    }
    transfers[transfer_count].source = (u32)packet;
    transfers[transfer_count].destination = (u32)sif_cmd_iop_buffer_address;
    transfers[transfer_count].size = packet_size;
    packet->f8 = command;
    packet->f0 = packet_size;
    transfers[transfer_count].attribute = 0x44;
    transfer_count++;
    sif_write_back_dcache(packet, packet_size);
    if (mode & 1) {
        return sif_set_dma_interrupt(transfers, transfer_count);
    }
    return sif_set_dma(transfers, transfer_count);
}
