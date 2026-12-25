/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 bn_init(void *);                  /* extern */

/* Initializes a Montgomery context: clears its counters and flags and its three bignums at 0xC,
   0x20 and 0x34. */
void bn_mont_ctx_init(void *mont) {
    (*(s32 *)((u8 *)(mont) + 0)) = 0;
    (*(s32 *)((u8 *)(mont) + 8)) = 0;
    bn_init(mont + 0xC);
    bn_init(mont + 0x20);
    bn_init(mont + 0x34);
    (*(s32 *)((u8 *)(mont) + 0x50)) = 0;
}
