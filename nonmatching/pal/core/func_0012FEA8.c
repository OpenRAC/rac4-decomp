/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 0/8 after relocation masking. Link unverified.
 * The tail jump points to 0x0021DB1C in core.bss. Its runtime binding is unknown. The callee name and prototype are provisional.
 * Reproduce with python3 tools/check_func.py --version pal func_0012FEA8 nonmatching/pal/core/func_0012FEA8.c --diff
 */
#include "common.h"
extern void func_0021DB1C(void);
void func_0012FEA8(void) {
    func_0021DB1C();
}
