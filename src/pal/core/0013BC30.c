/* cflags: @ee29 -O2 -G0 */
#include "common.h"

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

extern PadSlot D_001AF090[2][4];
extern PadSnapshot *func_0013B8C8(s32 port, s32 slot, PadSnapshot *out);

s32 func_0013BC30__pal(s32 port, s32 slot, s32 index, s32 field)
{
    PadSnapshot pad;

    if (!D_001AF090[port][slot].open) {
        return 0;
    }
    func_0013B8C8(port, slot, &pad);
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
