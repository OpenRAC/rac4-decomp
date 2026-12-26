/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void *pad_get_dma_data(s32 arg0, s32 arg1, void *out);
extern s32 pad_port_states[][4][7];

/* Returns byte 0x71 of the record `pad_get_dma_data` yields, or 0 when the word at 0x10 is clear. */
u8 sce_pad_get_req_state(s32 arg0, s32 arg1) {
    if (pad_port_states[arg0][arg1][4] == 0) {
        return 0;
    }
    return *((u8 *)pad_get_dma_data(arg0, arg1, 0) + 0x71);
}
