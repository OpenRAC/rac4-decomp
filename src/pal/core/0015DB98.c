#include "common.h"
#include "names/pal/core.h"

s32 *net_heap_free(void);
extern s32 * net_heap_free();

/* PAL: from rac3-decomp's func_00381D08 */
void func_0015DB98(void) {
    net_heap_free();
}
