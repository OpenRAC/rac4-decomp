#include "common.h"
#include "names/levels.h"

void dnas_write_fixed_block();                              /* extern */

/* Calls `dnas_write_fixed_block`. */
void dnas_request_copy_block(void) {
    dnas_write_fixed_block();
}
