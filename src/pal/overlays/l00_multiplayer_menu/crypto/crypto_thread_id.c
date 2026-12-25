/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

extern s64 (*D_L00_00498E20)(void);
extern s32 func_00127360(void);

/* Returns the thread id from the installed callback, or from the platform default. */
/* Use the registered key provider when available. */
s64 crypto_thread_id(void)
{
    if (D_L00_00498E20 == NULL)
        return func_00127360();
    return D_L00_00498E20();
}
