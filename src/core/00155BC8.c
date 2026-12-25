/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern s32 D_0016FC40;
extern s32 sif_set_sreg(s32, s32);
/* Clear state and dispatch mode one. */
void func_00155BC8(s32 a)
{
 if (a == 1) { D_0016FC40 = 0; sif_set_sreg(1, 0); }
}
