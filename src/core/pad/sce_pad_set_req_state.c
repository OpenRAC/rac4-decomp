/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 pad_port_states[][4][7];
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern void *pad_get_dma_data(s32 arg0, s32 arg1, void *out);
extern void dcache_sync_range(void *, void *);

/* from rac3-decomp's func_0012F4F0 */
s32 sce_pad_set_req_state(s32 port, s32 slot, s32 state)
{
    s32 r;
    u8 *pd;
    if (pad_port_states[port][slot][4] == 0) {
        return 0;
    }
    r = disable_interrupts();
    pd = (u8 *)pad_get_dma_data(port, slot, 0);
    pd[0x71] = state;
    dcache_sync_range(pd, pd + 0x7F);
    if (r == 1) {
        enable_interrupts();
    }
    return 1;
}
