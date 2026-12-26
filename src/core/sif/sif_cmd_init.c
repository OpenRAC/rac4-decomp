/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001218B8 (NTSC-U func_001218B8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    void *receive_buffer;
    void *f4;
    s32 iop_buffer;
    void *system_handlers;
    s32 system_handler_count;
    s32 user_handlers;
    s32 user_handler_count;
    s32 *sregs;
} SifCmdData;
typedef struct {
    void (*fn)(void *, void *);
    void *arg;
    s32 pad;
} SifCmdHandler;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    void *receive_buffer;
} BufferExchangePacket;
extern s32 sif_cmd_initialized[];
extern s32 sif_sregs[];
extern s32 sif_cmd_dmac_handler_id[];
extern u8 sif_cmd_receive_buffer[];
extern u8 D_001A6040[];
extern SifCmdData sif_cmd_state;
extern SifCmdHandler sif_system_cmd_handlers[];
extern BufferExchangePacket sif_cmd_init_packet;
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern void flush_cache(s32);
extern void sif_set_d_chain(void);
extern s32 add_dmac_handler(s32, void *, s32);
extern s32 enable_dmac_safe(s32);
extern u32 sif_get_reg();
extern s32 sif_set_reg(s32, s32);
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
extern void sif_cmd_set_remote_address();
extern void sif_cmd_set_sreg();
extern void sif_cmd_interrupt_handler();

/* Initializes the SIF command layer once: sets up buffers, handler tables and software
   registers, installs the DMA interrupt handler, then exchanges buffer addresses with the IOP. */
void sif_cmd_init(void)
{
    s32 i;
    s32 result;

    disable_interrupts();
    if (sif_cmd_initialized[0] != 0) {
        enable_interrupts();
        return;
    }
    sif_cmd_initialized[0] = 1;
    sif_cmd_state.receive_buffer = (void *)((u32)sif_cmd_receive_buffer | 0x20000000);
    sif_cmd_state.f4 = (void *)((u32)D_001A6040 | 0x20000000);
    sif_cmd_state.iop_buffer = 0;
    sif_cmd_state.system_handlers = sif_system_cmd_handlers;
    sif_cmd_state.system_handler_count = 0x20;
    sif_cmd_state.user_handlers = 0;
    sif_cmd_state.user_handler_count = 0;
    sif_cmd_state.sregs = sif_sregs;
    for (i = 0; i < 0x20; i++) {
        sif_system_cmd_handlers[i].fn = 0;
        sif_system_cmd_handlers[i].arg = 0;
    }
    for (i = 0; i < 0x20; i++) {
        sif_sregs[i] = 0;
    }
    sif_system_cmd_handlers[0].fn = sif_cmd_set_remote_address;
    sif_system_cmd_handlers[1].fn = sif_cmd_set_sreg;
    sif_system_cmd_handlers[0].arg = &sif_cmd_state;
    sif_system_cmd_handlers[1].arg = &sif_cmd_state;
    enable_interrupts();
    flush_cache(0);
    if (*(volatile u32 *)0x1000E010 & 0x20) {
        *(volatile u32 *)0x1000E010 = 0x20;
    }
    if (!(*(volatile u32 *)0x1000C000 & 0x100)) {
        sif_set_d_chain();
    }
    sif_cmd_dmac_handler_id[0] = add_dmac_handler(5, sif_cmd_interrupt_handler, 0);
    enable_dmac_safe(5);
    result = sif_get_reg(0x80000000);
    sif_cmd_state.iop_buffer = result;
    if (result != 0) {
        sif_cmd_init_packet.receive_buffer = sif_cmd_receive_buffer;
        sceSifSendCmd(0x80000000, (s32)&sif_cmd_init_packet, 0x14, 0, 0, 0);
        return;
    }
    while (!(sif_get_reg(4) & 0x20000)) {
    }
    result = sif_get_reg(2);
    sif_cmd_state.iop_buffer = result;
    sif_set_reg(0x80000000, result);
    sif_set_reg(0x80000001, (s32)&sif_cmd_state);
    sif_cmd_init_packet.receive_buffer = sif_cmd_receive_buffer;
    sif_cmd_init_packet.fC = 0;
    sceSifSendCmd(0x80000002, (s32)&sif_cmd_init_packet, 0x14, 0, 0, 0);
}
