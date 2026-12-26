/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 data[0x58];
    s32 frame;
    u8 pad5C[0x80 - 0x5C];
} PadDmaData;
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} PadPortState;
extern PadPortState pad_port_states[2][4];
extern PadDmaData *pad_get_dma_data(s32, s32, PadDmaData *);

/* from rac3-decomp's func_0012F470 */
s32 sce_pad_get_state(s32 port, s32 slot)
{
    PadDmaData out;
    if (pad_port_states[port][slot].open == 0) {
        return 0x63;
    }
    pad_get_dma_data(port, slot, &out);
    if (out.pad5C[0x14] == 6) {
        if (out.pad5C[0x15] == 2) {
            return 5;
        }
    }
    return out.pad5C[0x14];
}
