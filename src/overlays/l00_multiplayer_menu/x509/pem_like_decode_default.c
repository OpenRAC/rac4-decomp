/* cflags: @ee29 */
#include "menu_lookup.h"
#include "names/levels.h"

/* Runs the decoder with the default specification and the four arguments. */
s32 pem_like_decode_default(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return run_menu_lookup(pem_like_default_spec, arg0, arg1, arg2, arg3);
}
