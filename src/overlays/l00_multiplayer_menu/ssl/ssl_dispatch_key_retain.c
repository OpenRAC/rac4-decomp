/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void (*ssl_method_key_retain)(s32);
void ERR_put_error(s32, s32, s32, s32, s32);

/* Takes a reference on a key through the installed certificate method. Without one, records SSL
   error function 136 with reason 14. */
void ssl_dispatch_key_retain(s32 key) {
    if (ssl_method_key_retain == NULL) {
        ERR_put_error(0x1A, 0x88, 0xE, 0, 0);
        return;
    }
    ssl_method_key_retain(key);
}
