/* cflags: -O2 -G8 */
#include "common.h"

extern int D_0021E824;
extern int func_00665A28(int);

/* Returns `a1`, or 0 when some moby in the chain from +0x20 of `object` passes func_00665A28 or has
   class 9867. With D_0021E824 equal to 1 or no chain it returns `a1` unchanged. */
/* Clear the float result when a linked entry passes either retail test. */
float func_L01_004ED1B0(float a1, int unused, int object)
{
    int link;

    if (!*(int *)(object + 32)) return a1;
    link = *(int *)(object + 32);
    if (D_0021E824 == 1) return a1;
    while (link) {
        if (func_00665A28(link) || *(short *)(link + 188) == 9867) {
            a1 = 0.0f;
            break;
        }
        link = *(int *)(link + 184);
    }
    return a1;
}
