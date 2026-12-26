/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern char des_parity_key_type[];

/* Store the address of the key table and return 1. */
s32 des_parity_key_type_get(void **out)
{
    *out = des_parity_key_type;
    return 1;
}
