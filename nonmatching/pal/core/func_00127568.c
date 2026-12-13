/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 0/124 after relocation masking. COP0 inline assembly outside the matching policy.
 * Matches at link with a shared inline COP0 read. Kept out of src until a permitted implementation is available.
 * Reproduce with python3 tools/check_func.py --version pal func_00127568 nonmatching/pal/core/func_00127568.c --diff
 */
#include "../nonmatching/pal/core/ee_status.h"
extern void func_001274C0(void *, void *);

void func_00127568(void *start, void *end) {
    s32 enabled = begin_operation();
    func_001274C0((void *)((u32)start & ~63U), (void *)((u32)end & ~63U));
    if (enabled)
        func_0012D470();
}
