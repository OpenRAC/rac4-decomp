/* cflags: @ee29 -O1 -G0 */
/* PAL SCES_532.85 near miss. BYTES 8/36 (2 words differ).
 * The predicate requires a positive first field and a nonpositive second field.
 * The compiler tests 0 < second and inverts it instead of comparing second < 1.
 * There are no relocations. Reproduce with python3 tools/check_func.py --version pal
 * func_L02_004D1630 nonmatching/pal/l02_catacrom_graveyard/func_L02_004D1630.c --diff.
 */
#include "common.h"

typedef struct {
    u8 pad00[0x6C];
    s32 first;
    s32 second;
} ObjectConditions;

s32 func_L02_004D1630(const u8 *object)
{
    const ObjectConditions *vars = *(ObjectConditions *const *)(object + 0xAC);
    return vars->first > 0 && vars->second <= 0;
}
