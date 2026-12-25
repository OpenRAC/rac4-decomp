/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x58];
    s32 x58;
    u8 pad5C[4];
    s32 x60;
    u8 pad64[3];
    u8 b67;
    u8 pad68[8];
    u8 b70;
    u8 b71;
    u8 pad72[0xE];
} PadData;

typedef struct {
    PadData *f0;
    void *f4;
    void *f8;
    s32 fC;
    s32 f10;
    u8 pad14[8];
} PadSlot;

typedef struct { PadSlot s[4]; } PadPort;

extern PadPort D_1AF010[];
extern u8 D_1AEFC0[];
extern s32 D_1AF100[][4][8];
extern s32 D_1AF200[];
extern s32 D_00167C1C;
extern char D_001950E8[];
extern char D_00195118[];
extern void libc_memset(void *, s32, s32);
extern void kprintf(char *fmt, ...);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

/* Opens a controller port and slot with a 64-byte aligned DMA buffer and records it. Returns the
   server's result, or 0 for a misaligned buffer or a port already open. */
s32 pad_port_open(s32 port, s32 slot, PadData *dma_buffer) {
    s32 i;
    PadData *c;
    s32 *request;
    s32 *request_block;
    if ((u32)dma_buffer & 0x3F) {
        if (D_00167C1C != 0) {
            kprintf(D_001950E8, dma_buffer);
        }
        return 0;
    }
    if (D_1AF010[port].s[slot].f10 == 1) {
        if (D_00167C1C != 0) {
            kprintf(D_00195118, port, slot);
        }
        return 0;
    }
    c = dma_buffer;
    for (i = 0; i < 2; i++) {
        c->x58 = 0;
        c->b70 = 5;
        c->b71 = 2;
        c->b67 = 0;
        libc_memset(c, 0xFF, 0x20);
        c->x60 = 0;
        c++;
    }
    request = D_1AF200;
    request[0] = 1;
    request[1] = port;
    request[2] = slot;
    request[4] = (s32)dma_buffer;
    if (sce_sif_call_rpc(D_1AEFC0, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        return 0;
    }
    request_block = D_1AF100[port][slot];
    D_1AF010[port].s[slot].f10 = 1;
    D_1AF010[port].s[slot].f0 = dma_buffer;
    D_1AF010[port].s[slot].f8 = *(void **)&request[5];
    D_1AF010[port].s[slot].f4 = request_block;
    *request_block = 0;
    D_1AF010[port].s[slot].fC = 0;
    return request[3];
}
