/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-schedule-insns -fno-schedule-insns2 */
/* PAL SCES_532.85 near miss.
 * BYTES 4/76 (2 words differ). Initializes the two dispatch pointers and state. The epilogue restores s0 and
 * ra in the opposite order.
 * Reproduce: python3 tools/check_func.py --version pal func_01EF4E64 nonmatching/pal/net/func_01EF4E64.c
 * --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[8];
    const void *dispatch;
    s32 state;
    u8 pad10[0x70];
    const void *auxDispatch;
} DispatchState;

extern void func_01EF58AC(void *, s32);
extern void func_01EF588C(void *, s32);
extern const u8 D_00170038[];
extern const u8 D_00170090[];

void func_01EF4E64(DispatchState *state, s32 mode)
{
    const void *dispatch;
    const void *auxDispatch;
    func_01EF58AC(state, mode);
    dispatch = D_00170038;
    auxDispatch = D_00170090;
    state->dispatch = dispatch;
    state->auxDispatch = auxDispatch;
    func_01EF588C(state, 1);
    state->state = 0;
}
