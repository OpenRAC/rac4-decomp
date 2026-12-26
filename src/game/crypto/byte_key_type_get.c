/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern char alg_buffer_entry_type[];

/* Store the address of the key table and return 1. */
s32 byte_key_type_get(void **out)
{
    *out = alg_buffer_entry_type;
    return 1;
}
