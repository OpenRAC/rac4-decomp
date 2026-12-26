/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

s32 entry_list_init(u8 *arg0);
void crypto_handle_reset_sub(u8 *object);
extern void *mem_set_checked(void *, s32, u32);
/* Initializes a cipher context: empties its entry list, resets the sub-object at 0x14 and clears
   the eight bytes at 0x28. */
void crypto_ctx_init(u8 *context) {
    entry_list_init(context);
    crypto_handle_reset_sub(context + 0x14);
    mem_set_checked(context + 0x28, 0, 8);
}
