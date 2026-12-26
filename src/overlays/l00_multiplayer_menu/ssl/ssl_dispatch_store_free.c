/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void (*ssl_method_store_free)(void);
void ERR_put_error(s32, s32, s32, s32, s32);

/* Frees a certificate store through the installed certificate method. Without one, records SSL
   error function 146 with reason 14. */
void ssl_dispatch_store_free(void) {
    if (ssl_method_store_free == NULL) {
        ERR_put_error(0x1A, 0x92, 0xE, 0, 0);
        return;
    }
    ssl_method_store_free();
}
