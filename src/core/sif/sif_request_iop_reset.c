/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124138 (NTSC-U func_00124138, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* IOP reset request packet over DMA; 2.9-ee-991111 */
typedef struct {
    u32 f0 : 8;
    u32 f0_8 : 24;
    u32 f4;
    s32 f8;
    u32 fC;
    s32 f10;
    s32 f14;
    char f18[0x50];
} __attribute__((aligned(16))) Type1;

typedef struct {
    void *source;
    u32 destination;
    s32 size;
    s32 attribute;
} SifDmaTransfer;

extern void iop_notify_reset_events(s32, s32);
extern void sif_stop_dma(void);
extern u32 sif_get_reg(s32);
extern void sif_set_reg(s32, s32);
extern s32 sif_set_dma(SifDmaTransfer *, s32);
extern void sif_write_back_dcache();
extern Type1 sif_iop_reset_packet;

/* Builds an IOP reset command (0x80000003) holding the argument string and mode and sends it
   over SIF DMA. Returns 1 if the transfer was queued and 0 otherwise. */
s32 sif_request_iop_reset(const char *args, s32 mode) {
    SifDmaTransfer transfer;
    u32 iop_address;
    s32 i;

    iop_notify_reset_events(0, 0);
    iop_notify_reset_events(1, 0);
    sif_stop_dma();
    iop_address = sif_get_reg(0x80000000);
    sif_iop_reset_packet.f14 = mode;
    for (i = 0; args[i] != 0; i++) {
        sif_iop_reset_packet.f18[i] = args[i];
    }
    sif_iop_reset_packet.f4 = 0;
    sif_iop_reset_packet.f10 = i;
    sif_iop_reset_packet.f8 = 0x80000003;
    sif_iop_reset_packet.f0_8 = 0;
    sif_iop_reset_packet.f0 = 0x68;
    transfer.source = &sif_iop_reset_packet;
    transfer.destination = iop_address;
    transfer.size = 0x68;
    transfer.attribute = 0x44;
    sif_write_back_dcache(&sif_iop_reset_packet, 0x68);
    sif_set_reg(4, 0x40000);
    if (sif_set_dma(&transfer, 1) != 0) {
        sif_set_reg(4, 0x10000);
        sif_set_reg(4, 0x20000);
        sif_set_reg(0x80000002, 0);
        sif_set_reg(0x80000000, 0);
        return 1;
    }
    return 0;
}
