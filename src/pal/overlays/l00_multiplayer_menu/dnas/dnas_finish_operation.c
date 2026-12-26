/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10544];
    u8 pending[32];
    u8 pad10564[0x106B4 - 0x10564];
    s32 state;
    u8 pad106B8[0x106D4 - 0x106B8];
    s32 semaphore;
    u8 pad106D8[0x10720 - 0x106D8];
    s32 (*reset)(void);
} MenuState;

extern MenuState D_L00_004885B0;
extern s32 wait_sema(s32);
extern s32 dnas_transition(s32 state, s32 mode, u32 value);

/* Reset pending flags and dispatch a state change after taking the semaphore. */
void dnas_finish_operation(s32 mode, s32 closing)
{
    u8 *pending;
    u32 i;

    D_L00_004885B0.reset();
    pending = D_L00_004885B0.pending;
    for (i = 0; i < 32; ++i) {
        pending[i] = 0;
    }
    wait_sema(D_L00_004885B0.semaphore);
    dnas_transition(0, closing ? -1 : D_L00_004885B0.state, mode);
}
