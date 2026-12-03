/* Not matching yet: SIZE 44/36, compiler materializes a zero quadword and schedules stores differently.
 * Reproduce with python3 tools/check_func.py --version pal func_00421C48 nonmatching/pal/game/func_00421C48.c --diff
 */

#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u128 f0;
    u128 f10;
    u8 pad20[0x10];
    u32 f30;
    u32 f34;
    s16 f38;
    s16 f3A;
    u8 pad3C[2];
    s8 f3E;
} Type1;

/* Clear the selected fields and set the signed fields to their sentinel. */
void func_00421C48(Type1 *arg0)
{
    arg0->f0 = 0;
    arg0->f3E = -1;
    arg0->f10 = 0;
    arg0->f30 = 0;
    arg0->f34 = 0;
    arg0->f38 = -1;
    arg0->f3A = -1;
}
