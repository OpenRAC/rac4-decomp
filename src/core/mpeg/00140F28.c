/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern s32 mpeg_error(s32, u8 *);
extern u8 D_00195498[];

/* from rac3-decomp's func_001347D0 */
void func_00140F28(s32 a) {
    mpeg_error(a, D_00195498);
}
