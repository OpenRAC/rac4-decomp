/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012F2A0 (NTSC-U func_0012F2A0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 f0[0x58];
    s32 f58;
    u8 pad5C[0x80 - 0x5C];
} PadData;

typedef struct {
    PadData *f0;
    u8 pad4[0x1C - 4];
} PadSlot;

extern PadSlot D_001AF010[2][4];
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern void func_00127438(void *, void *);

/* Returns the newer of a slot's two IOP-written data buffers, optionally copying it to `out`.
   Interrupts are disabled while it reads. */
PadData *pad_get_dma_data(s32 port, s32 slot, PadData *out)
{
    s32 interrupts_were_on;
    PadData *buffers;
    s32 i;

    interrupts_were_on = disable_interrupts();
    buffers = D_001AF010[port][slot].f0;
    func_00127438(buffers, (u8 *)buffers + 0xFF);
    i = buffers[0].f58 < buffers[1].f58;
    if (out != 0) {
        *out = buffers[i];
    }
    if (interrupts_were_on == 1) {
        enable_interrupts();
    }
    return &buffers[i];
}
