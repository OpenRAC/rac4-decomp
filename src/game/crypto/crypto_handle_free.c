/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/game.h"

void crypto_ctx_destroy(Request *);
extern s32 lib_free(void *);
/* Destroys and frees *handle_ptr if it is a valid cipher context, then sets *handle_ptr to null. */
void crypto_handle_free(Request **handle_ptr) {
    Request *handle = *handle_ptr;
    if (crypto_handle_validate(handle) == 0) {
        handle->self = 0;
        crypto_ctx_destroy(handle);
        lib_free(handle);
    }
    *handle_ptr = 0;
}
