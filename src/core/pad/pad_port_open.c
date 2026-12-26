/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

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
    PadData *dma_buffer;
    void *request_block;
    void *iop_buffer;
    s32 dma_id;
    s32 is_open;
    u8 pad14[8];
} PadSlot;

typedef struct { PadSlot s[4]; } PadPort;

extern PadPort pad_port_states_short[];
extern u8 pad_rpc_client_short[];
extern s32 pad_port_request_blocks[][4][8];
extern s32 pad_rpc_buffer_short[];
extern s32 pad_debug_messages_enabled;
extern char str_libpad_buffer_addr_is_not_64[];
extern char str_libpad_pad_port_is_already_open[];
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
        if (pad_debug_messages_enabled != 0) {
            kprintf(str_libpad_buffer_addr_is_not_64, dma_buffer);
        }
        return 0;
    }
    if (pad_port_states_short[port].s[slot].is_open == 1) {
        if (pad_debug_messages_enabled != 0) {
            kprintf(str_libpad_pad_port_is_already_open, port, slot);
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
    request = pad_rpc_buffer_short;
    request[0] = 1;
    request[1] = port;
    request[2] = slot;
    request[4] = (s32)dma_buffer;
    if (sce_sif_call_rpc(pad_rpc_client_short, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        return 0;
    }
    request_block = pad_port_request_blocks[port][slot];
    pad_port_states_short[port].s[slot].is_open = 1;
    pad_port_states_short[port].s[slot].dma_buffer = dma_buffer;
    pad_port_states_short[port].s[slot].iop_buffer = *(void **)&request[5];
    pad_port_states_short[port].s[slot].request_block = request_block;
    *request_block = 0;
    pad_port_states_short[port].s[slot].dma_id = 0;
    return request[3];
}
