/* cflags: @ee29 -O1 -G0 */
/* PAL SCES_532.85 near miss. BYTES 8/36 (2 words differ).
 * The predicate requires a positive first field and a nonpositive
 * second field. EE29 uses an inverted signed register comparison.
 * This leaf has no relocations.
 *
 * SN 1.14 at -O1 emits the immediate signed comparison. A shared
 * result and return preserve the branch but write the comparison
 * directly to the result register, eliminating the retail move.
 * That version is 32/36 bytes. Adding -fno-regmove or -fno-peephole
 * leaves its function bytes identical.
 *
 * Reproduce the retained comparison from the clone root with
 * python3 tools/check_func.py --version pal func_L02_004D1630 nonmatching/pal/l02_catacrom_graveyard/func_L02_004D1630.c --diff
 *
 * To reproduce the 32-byte variant, copy this source to
 * build/l02_predicate.c, set its flags to @sn114 -O1 -G0 and replace
 * the return expression with the following code.
 *     s32 result = 0;
 *     if (vars->first <= 0)
 *         goto done;
 *     result = vars->second < 1;
 * done:
 *     return result;
 * python3 tools/check_func.py --version pal func_L02_004D1630 build/l02_predicate.c --diff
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
