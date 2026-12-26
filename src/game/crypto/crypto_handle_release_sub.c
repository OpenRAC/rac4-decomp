/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

void alg_buffer_record_release(void *);
/* Releases the sub-object at offset 8 of p, if p is not null. */
void crypto_handle_release_sub(char *p) {
    if (p != 0) {
        alg_buffer_record_release(p + 8);
    }
}
