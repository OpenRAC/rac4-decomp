/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_free_slot(s32 *);
/* Dispatch the selected word if the array exists. */
void func_01EA48A8(s32 *p, u32 index)
{
    if (p) dme_free_slot(p + index);
}
