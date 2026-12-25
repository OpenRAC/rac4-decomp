/* cflags: -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 (*D_00466850[])(void);

/* Return the decoded X.509 name or null if the DER reader is missing. */
s32 func_L00_004F7CB8(void) {
    if (D_00466850[0] != 0) {
        return D_00466850[0]();
    }
    ERR_put_error(26, 125, 14, 0, 0);
    return 0;
}
