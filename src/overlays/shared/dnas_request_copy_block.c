#include "common.h"
#include "names/levels.h"

s32 dnas_write_fixed_block();                              /* extern */

/* Calls `dnas_write_fixed_block`. */
s32 dnas_request_copy_block(void) {
    return dnas_write_fixed_block();
}
