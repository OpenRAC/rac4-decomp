#include "common.h"
#include "names/core.h"
#include "names/game_data.h"

/* packet busy flags: the DMA interrupt handler clears them */
volatile s32 D_002206E8 = 0; /* volatile: the DMA interrupt handler */
extern s32 D_00221E38;
extern s32 D_00221E30;
extern s32 D_00221E28;
extern s32 D_00221E2C;
extern s32 D_00221E18[];
extern u32 *display_list_cursor;
extern s32 *func_00139AB8(s32);
extern void sce_dma_send(s32 *, s32);
extern void func_00126E20(s32);
extern void func_004E49D0(void);
extern void func_004E7688(void);
extern void func_004E7830(s32);

/* Close the current packet buffer with an end tag and send it as a DMA chain on channel 1; wait and swap if it overflowed. */
void func_004E7708(void) {
    s32 used;
    s32 flags;
    s32 overflowed;
    s32 peak_used;
    s32 *channel;
    used = (s32)display_list_cursor - D_00221E18[D_00221E2C];
    flags = D_002206E8 | 0x1F;
    peak_used = D_00221E38;
    if (peak_used < used) peak_used = used;
    D_002206E8 = flags;
    overflowed = D_00221E28 < used;
    D_00221E30 = used;
    D_00221E38 = peak_used;
    if (0 == overflowed || D_00221E2C == 0) {
        display_list_cursor[0] = 0x70000000;
        display_list_cursor[1] = 0;
        display_list_cursor[2] = 0;
        display_list_cursor[3] = 0;
        channel = func_00139AB8(1);
        *channel |= 0xC0;
        func_00126E20(0);
        sce_dma_send(channel, D_00221E18[D_00221E2C]);
        if (overflowed != 0) {
            func_004E7830(1);
            func_004E7688();
        }
    } else {
        D_002206E8 = 0;
        func_004E49D0();
    }
}
