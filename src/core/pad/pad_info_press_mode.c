/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} PadSlotState;
extern PadSlotState pad_port_states_short[2][4];
extern void *pad_get_dma_data(s32 arg0, s32 arg1, void *out);

// Calls `pad_get_dma_data` for an open slot and returns 1 when its status bytes say so.
s32 pad_info_press_mode(s32 port, s32 slot) {
    u8 out[0x80];

    if (pad_port_states_short[port][slot].open != 0) {
        pad_get_dma_data(port, slot, out);
        if (out[0x72] == 1) {
            goto ok;
        }
    }
fail:
    return 0;
ok:
    if (out[0x64] < 2) {
        goto fail;
    }
    if ((out[0x66] & 2) == 0) {
        goto fail;
    }
    return 1;
}
