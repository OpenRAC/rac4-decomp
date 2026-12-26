/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 is_open;
    s32 f14;
    s32 f18;
} PadSlotState;

typedef struct {
    PadSlotState s[4];
} PadPortSlots;

extern void sif_register_handler(u32, void (*)(void *, void *), void *);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern void pad_dispatch_event(void *, void *);

extern s32 pad_event_callback;
extern s32 D_00167CA4;
extern u8 pad_rpc_client[];
extern PadPortSlots pad_port_states[];
typedef struct {
    s32 size, pad[2], result;
    void *status;
    s32 value, rest[26];
} PadRequest;
extern PadRequest pad_rpc_buffer;

/* Clears the per-port pad state, sends the init request to the IOP and registers the pad command
   handler. Returns the server's result. */
s32 pad_init_module(void) {
    s32 i;
    s32 r;
    PadRequest *req;

    for (i = 0; i < 4; i++) {
        pad_port_states[0].s[i].is_open = 0;
        pad_port_states[0].s[i].f18 = 0;
        pad_port_states[0].s[i].f14 = 0;
        pad_port_states[1].s[i].is_open = 0;
        pad_port_states[1].s[i].f18 = 0;
        pad_port_states[1].s[i].f14 = 0;
    }
    req = &pad_rpc_buffer;
    req->status = 0;
    req->size = 0x10;
    req->value = D_00167CA4;
    if (sce_sif_call_rpc(pad_rpc_client, 1, 0, req, 0x80, req, 0x80, 0, 0) < 0) {
        return 0;
    }
    pad_event_callback = 0;
    r = disable_interrupts();
    sif_register_handler(0x80000019, pad_dispatch_event, 0);
    if (r == 1) {
        enable_interrupts();
    }
    return req->result;
}
