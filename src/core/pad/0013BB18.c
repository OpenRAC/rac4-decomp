/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern s32 D_001AF010[][4][7];
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern void *pad_get_dma_data(s32 arg0, s32 arg1, void *out);
extern void func_00127438(void *, void *);

/* from rac3-decomp's func_0012F4F0 */
s32 func_0013BB18(s32 port, s32 slot, s32 state)
{
    s32 r;
    u8 *pd;
    if (D_001AF010[port][slot][4] == 0) {
        return 0;
    }
    r = disable_interrupts();
    pd = (u8 *)pad_get_dma_data(port, slot, 0);
    pd[0x71] = state;
    func_00127438(pd, pd + 0x7F);
    if (r == 1) {
        enable_interrupts();
    }
    return 1;
}
