/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F7320. */
#include "common.h"

typedef struct {
    const s8 *name;
} PalNamedOperation;

extern s32 func_L00_00533988(const s8 *, const s8 *);

s32 func_L00_00533630(const PalNamedOperation **out, const PalNamedOperation **ops, const u8 *name)
{
    s8 lower[48];
    s32 i;

    for (i = 0; name[i] != 0; i++) {
        lower[i] = (u8)(name[i] - 'A') < 26 ? name[i] + ('a' - 'A') : name[i];
    }
    lower[i] = 0;

    for (i = 0; ops[i] != NULL; i++) {
        if (func_L00_00533988(ops[i]->name, lower) == 0) {
            *out = ops[i];
            return 0;
        }
    }
    return 0x217;
}
