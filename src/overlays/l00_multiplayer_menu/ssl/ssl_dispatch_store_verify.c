/* Ported from func_L39_004BC120 in OpenRAC rac3-uya-decomp-pal (src/levels/39_multiplayer_menu/L39_004BC120.c, GPL-3): the rac3 contributors' C, renamed to rac4's symbols. */
/* cflags: -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern s32 (*ssl_method_store_verify[])(void *, s32);

/* Calls the installed store verification method and returns its result, or 0 when none is
   installed. */
s32 ssl_dispatch_store_verify(void *store, s32 callback) {
    if (ssl_method_store_verify[0] != 0) {
        return ssl_method_store_verify[0](store, callback);
    }
    return 0;
}
