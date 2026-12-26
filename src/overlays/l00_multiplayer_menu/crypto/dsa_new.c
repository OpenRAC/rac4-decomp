#include "common.h"
#include "names/levels.h"

extern void ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void *crypto_lib_state_get(void);

/* Creates a DSA key through the library state's hook at +0x20, or reports an error when there is
   none. */
s32 dsa_new(void) {
    s32 (*f)(void) = *(s32 (**)(void))((char *)crypto_lib_state_get() + 0x20);

    if (f != 0) {
        return f();
    }
    ERR_put_error(0xA, 0x68, 0xE, 0, 0);
    return 0;
}
