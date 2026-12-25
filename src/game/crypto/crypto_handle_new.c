/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/game.h"

void *lib_malloc(s32);
void crypto_ctx_init(u8 *);
extern char D_003CBCCC[];
/* Allocates a cipher context, initializes it and marks it valid with a pointer to itself.
   Returns 0, or 0x206 when out of memory. */
s32 crypto_handle_new(Request **handle_out) {
    Request *handle = lib_malloc(0x38);
    *handle_out = handle;
    if (handle == 0) {
        return 0x206;
    }
    crypto_ctx_init((u8 *)handle);
    handle->self = handle;
    handle->value = D_003CBCCC;
    return 0;
}
