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
    u8 pad50[0x64 - 0x50];
    u8 mode;
    u8 pad65[0x6A - 0x65];
    u8 actuatorCount;
    u8 pad6B[0x72 - 0x6B];
    u8 ready;
    u8 pad73[0x80 - 0x73];
} PadSnapshot;

extern PadSlot pad_port_states[2][4];
extern PadSnapshot *pad_get_dma_data(s32 port, s32 slot, PadSnapshot *out);

/* Returns actuator information of an open, ready controller: the actuator count when `index` is
   -1, otherwise byte `field` - 1 of that actuator's entry. Returns 0 when unavailable. */
s32 pad_info_act(s32 port, s32 slot, s32 index, s32 field)
{
    PadSnapshot pad;

    if (!pad_port_states[port][slot].open) {
        return 0;
    }
    pad_get_dma_data(port, slot, &pad);
    if (pad.ready != 1 || pad.mode < 2) {
        return 0;
    }
    if (index < pad.actuatorCount) {
        if (index == -1) {
            return pad.actuatorCount;
        }
        switch (field) {
        case 1:
            return pad.actuators[index][0];
        case 2:
            return pad.actuators[index][1];
        case 3:
            return pad.actuators[index][2];
        case 4:
            return pad.actuators[index][3];
        default:
            return 0;
        }
    }
    return 0;
}
