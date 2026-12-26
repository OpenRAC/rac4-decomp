/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern void alg_buffer_record_init(void *);

/* Resets the sub-object at offset 8 and clears the object's first word. */
void crypto_handle_reset_sub(u8 *object)
{
    alg_buffer_record_init(object + 8);
    *(s32 *)object = 0;
}
