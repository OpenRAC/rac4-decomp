/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern u8 crypto_cipher_param_method_table;

/* Stores the address of a constant table in `table_out` and returns 0. */
s32 crypto_get_cipher_param_methods(void **table_out)
{
    *table_out = &crypto_cipher_param_method_table;
    return 0;
}
