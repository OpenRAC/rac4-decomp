/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s64 (*D_L00_00498E20)(void);
extern s32 func_00127360(void);

/* Use the registered key provider when available. */
s64 func_L00_004FB0B0(void)
{
    if (D_L00_00498E20 == NULL)
        return func_00127360();
    return D_L00_00498E20();
}
