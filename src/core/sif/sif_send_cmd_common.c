/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121C38 (NTSC-U func_00121C38, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u32 f0 : 8;
    u32 f0_8 : 24;
    void *f4;
    s32 f8;
    u32 fC;
} SifCmdHeader;

typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
    s32 fC;
} SifDmaTransfer;

extern void *D_001A60A0;
extern void func_00129CE0(void *, s32);
extern s32 func_00126F70(SifDmaTransfer *, s32);
extern s32 func_00126F60(SifDmaTransfer *, s32);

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
        transfers[0].f0 = (u32)extra;
        transfers[0].f4 = (u32)remote_address;
        transfers[0].f8 = extra_size;
        transfers[0].fC = 0;
        packet->f4 = (void *)remote_address;
        packet->f0_8 = extra_size;
        if (mode & 4) {
            func_00129CE0((void *)extra, extra_size);
        }
    } else {
        packet->f0_8 = 0;
        packet->f4 = 0;
    }
    transfers[transfer_count].f0 = (u32)packet;
    transfers[transfer_count].f4 = (u32)D_001A60A0;
    transfers[transfer_count].f8 = packet_size;
    packet->f8 = command;
    packet->f0 = packet_size;
    transfers[transfer_count].fC = 0x44;
    transfer_count++;
    func_00129CE0(packet, packet_size);
    if (mode & 1) {
        return func_00126F70(transfers, transfer_count);
    }
    return func_00126F60(transfers, transfer_count);
}
