#include "common.h"

/* Wrapper: calls func_0062CD38 with a3 = -1, passing a0 to a2 through. */
extern void func_0062CD38();

/* Calls func_0062CD38 with the three arguments and -1 as the fourth. */
void func_L00_0061E5A0(s32 a0, s32 a1, s32 a2) {
    func_0062CD38(a0, a1, a2, -1);
}
