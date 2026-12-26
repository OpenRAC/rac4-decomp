/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} PadSlotState;
extern PadSlotState pad_port_states[2][4];
extern s32 pad_set_button_mask(s32, s32, s32);

/* from rac3-decomp's func_0012FC78 */
s32 sce_pad_enter_press_mode(s32 port, s32 slot) {
    if (pad_port_states[port][slot].open == 0) {
        return 0;
    }
    return pad_set_button_mask(port, slot, 0xFFF);
}
