/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/resident_data.h"

extern s32 mc_done_semaphore[];
extern s32 func_00126BD0(s32 semaphore);

/* Card RPC completion callback: signals the done semaphore. */
void func_0013A148__pal(void *argument)
{
    func_00126BD0(mc_done_semaphore[0]);
}
