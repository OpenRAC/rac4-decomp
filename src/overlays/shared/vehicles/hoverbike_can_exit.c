/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Returns true when the byte at +0x211 of the moby's pvars is zero and the moby is not in state
   3. */
s32 hoverbike_can_exit(void *moby)
{
    if (*(u8 *)((u8 *)*(void **)((u8 *)moby + 172) + 529) == 0) {
        return *(u8 *)((u8 *)moby + 32) != 3;
    }
    return 0;
}
