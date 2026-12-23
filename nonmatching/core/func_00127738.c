/* Not matching yet: BYTES 0/104, kept out of src/ by the build rules (a private header) (tools/try_func.py func_00127738 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 0/104 after relocation masking. COP0 inline assembly outside the matching policy.
 * Matches at link with a shared inline COP0 read and sync barrier. Kept out of src until a permitted implementation is available.
 * Reproduce with python3 tools/check_func.py --version pal func_00127738 nonmatching/pal/core/func_00127738.c --diff
 */
#include "../nonmatching/pal/core/ee_status.h"
extern s32 func_00126900(s32);

s32 func_00127738(s32 id) {
    s32 enabled = begin_operation();
    s32 result = func_00126900(id);
    return finish_operation(enabled, result);
}
