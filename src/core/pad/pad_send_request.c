/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/boot_elf/core/12EDD0.c (func_0012EFA0). */
typedef struct { u32 f0; s32 *f4; u8 *f8; s32 fC; u8 pad10[0xC]; } PadSlot;
typedef struct { PadSlot s[4]; } PadPort;
typedef struct { u32 src; u32 dest; s32 size; s32 attr; } SifDmaDescriptor;
extern PadPort D_001AF010[];
extern s32 D_00167C1C;
extern char D_001950C8[];

/* Sends the pending command block of a port and slot to the IOP by DMA, using the two buffers in
   turn. Returns 0 if the previous transfer is still running or the DMA cannot start. */
s32 pad_send_request(s32 port, s32 slot) {
    extern s32 func_00126F40(s32);
    extern void func_00127438(void *, void *);
    extern s32 func_00126F60();
    SifDmaDescriptor dmat[16];
    s32 *request;
    s32 sequence;
    s32 dma_id;
    u8 *dest;
    request = D_001AF010[port].s[slot].f4;
    if (D_001AF010[port].s[slot].fC != 0) {
        if (func_00126F40(D_001AF010[port].s[slot].fC) >= 0) {
            if (D_00167C1C != 0) {
                kprintf(D_001950C8);
            }
            return 0;
        }
    }
    sequence = *request + 1;
    dest = D_001AF010[port].s[slot].f8;
    *request = sequence;
    dest += (sequence & 1) << 5;
    func_00127438(request, (u8 *)request + 0x1F);
    dmat[0].dest = (u32)dest;
    dmat[0].src = (u32)request;
    dmat[0].size = 0x20;
    dmat[0].attr = 0;
    dma_id = func_00126F60(dmat, 1);
    if (dma_id == 0) {
        if (D_00167C1C != 0) {
            kprintf(D_001950C8);
        }
        return 0;
    }
    D_001AF010[port].s[slot].fC = dma_id;
    return 1;
}
