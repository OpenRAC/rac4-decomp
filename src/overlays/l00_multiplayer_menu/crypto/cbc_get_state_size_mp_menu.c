/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Report the size of this kind of record. */
s32 cbc_get_state_size_mp_menu(s32 *size)
{
    *size = 0x10;
    return 0;
}
