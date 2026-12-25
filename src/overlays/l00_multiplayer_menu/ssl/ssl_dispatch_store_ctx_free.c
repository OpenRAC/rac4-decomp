/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BC228). */
extern s32 ssl_method_store_ctx_free[];
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Frees a store context through the installed certificate method. Without one, records SSL error
   function 152 with reason 14. */
void ssl_dispatch_store_ctx_free(void *context) {
    if (ssl_method_store_ctx_free[0] != 0) {
        ((void (*)(void *))ssl_method_store_ctx_free[0])(context);
    } else {
        ERR_put_error(26, 152, 14, 0, 0);
    }
}
