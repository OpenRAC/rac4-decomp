#include "common.h"

extern s32 func_L01_0056A718(u8 *arg0, s32 arg1);
extern s32 func_L01_0056B748(void *);

/* Returns 1 when the object at +0xAC reports no pending work after its check, otherwise 0 */
s64 func_L01_00453930(u8 *arg0) {
    u8 *s0;
    s64 s1;

    s1 = 0;
    s0 = *(u8 **)(arg0 + 0xAC);
    if (func_L01_0056B748(s0) != 0) {
        s32 t = (func_L01_0056A718(s0, -1) == 0);
        s1 = t;
    }
    return s1;
}
