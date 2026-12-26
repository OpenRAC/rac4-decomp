/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} PadSlot;

typedef struct {
    u8 pad00[0x30];
    u8 actuators[8][4];
    u16 modes[10];
    u8 mode;
    u8 id;
    u8 pad66[2];
    u8 modeCount;
    u8 modeIndex;
    u8 actuatorCount;
    u8 pad6B[6];
    u8 request;
    u8 ready;
    u8 pad73[0x80 - 0x73];
} PadSnapshot;

extern PadSlot pad_port_states[2][4];
extern PadSnapshot *pad_get_dma_data(s32 port, s32 slot, PadSnapshot *out);

/* Returns controller mode information selected by `field`: 1 the current mode id, 2 the current
   extended mode, 3 its index, 4 the mode count or the mode at `index`. Returns 0 when
   unavailable. */
s32 pad_info_mode(s32 port, s32 slot, s32 field, s32 index)
{
    PadSnapshot pad;

    if (!pad_port_states[port][slot].open) {
        return 0;
    }
    pad_get_dma_data(port, slot, &pad);
    if (pad.ready != 1 || pad.request == 2) {
        return 0;
    }
    switch (field) {
    case 1:
        if (pad.id != 0xF3)
            return pad.id >> 4;
        break;
    case 2:
        if (pad.mode != 1)
            return pad.modes[pad.modeIndex];
        break;
    case 3:
        if (pad.mode != 1)
            return pad.modeIndex;
        break;
    case 4:
        if (pad.mode != 1) {
            if (index == -1)
                return pad.modeCount;
            if (index < pad.modeCount)
                return pad.modes[index];
        }
        break;
    }
    return 0;
}
