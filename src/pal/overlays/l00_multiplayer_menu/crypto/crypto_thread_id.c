/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s64 (*crypto_id_callback)(void);
extern s32 libc_glue_getpid(void);

/* Returns the thread id from the installed callback, or from the platform default. */
/* Use the registered key provider when available. */
s64 crypto_thread_id(void)
{
    if (crypto_id_callback == NULL)
        return libc_glue_getpid();
    return crypto_id_callback();
}
