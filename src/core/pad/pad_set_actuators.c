/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012F918 (NTSC-U func_0012F918, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* libpad: set the actuator alignment; 2.9-ee-991111 */
typedef struct { u8 pad0[4]; s32 x4; s32 x8; u8 act[6]; } PadCommand;
typedef struct { u8 pad0[4]; PadCommand *x4; u8 pad8[0x1C - 8]; } PadSlot;

extern void pad_get_dma_data(s32, s32, u8 *);
extern s32 pad_send_request(s32, s32);
extern PadSlot D_001AF010[][4];

/* Writes six actuator bytes into a slot's command block and sends it, if the controller is
   ready. Returns 1 on success. */
s32 pad_set_actuators(s32 port, s32 slot, u8 *values) {
    u8 pad_data[0x80];
    PadCommand *buf;
    s32 i;

    pad_get_dma_data(port, slot, pad_data);
    if (pad_data[0x72] != 1) {
        return 0;
    }
    buf = D_001AF010[port][slot].x4;
    for (i = 0; i < 6; i++) {
        buf->act[i] = values[i];
    }
    buf->x4 = 1;
    buf->x8 = 6;
    if (pad_send_request(port, slot) != 1) {
        return 0;
    }
    return 1;
}
