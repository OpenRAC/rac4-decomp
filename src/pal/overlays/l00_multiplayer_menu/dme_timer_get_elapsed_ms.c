/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

extern s32 func_L00_00557ED0(void);

s32 dme_timer_get_elapsed_ms(void)
{
    return func_L00_00557ED0();
}
