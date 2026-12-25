/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004D5420. */
#include "common.h"
#include "names/pal/levels.h"

extern u8 D_L00_004885B0[];
extern void dnas_finish_operation(s32 mode, s32 closing);
extern s32 func_00126BF0(s32 semaphore);
extern s32 func_00126BE0(s32 semaphore);
extern s32 func_00126BC0(s32 semaphore);

/* Ends the current operation, clears the abort flag under its semaphore and releases it. */
void dnas_reset_after_abort(void)
{
    u8 *state = D_L00_004885B0;

    dnas_finish_operation(0, 1);
    func_00126BF0(*(s32 *)(state + 0x106C4));
    func_00126BE0(*(s32 *)(state + 0x106C8));
    *(s32 *)(state + 0x106F4) = 0;
    func_00126BC0(*(s32 *)(state + 0x106C8));
}
