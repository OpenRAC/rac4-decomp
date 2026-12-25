/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BC1E0). */
extern s32 ssl_method_store_ctx_init[];
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Initializes a store context through the installed certificate method. Without one, records SSL
   error function 143 with reason 14. */
s32 ssl_dispatch_store_ctx_init(void *context, void *store, void *cert, void *chain) {
    if (ssl_method_store_ctx_init[0] != 0) {
        return ((s32 (*)(void *, void *, void *, void *))ssl_method_store_ctx_init[0])(context, store, cert, chain);
    }
    ERR_put_error(26, 143, 14, 0, 0);
}
