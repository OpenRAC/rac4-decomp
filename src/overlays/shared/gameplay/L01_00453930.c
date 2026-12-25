#include "common.h"

extern s32 func_L01_0056A718(u8 *arg0, s32 arg1);
extern s32 func_L01_0056B748(void *);

/* Returns 1 when the objective's condition check passes and no object is still counted against
   it, otherwise 0. */
s64 func_L01_00453930(u8 *moby) {
    u8 *vars;
    s64 complete;

    complete = 0;
    vars = *(u8 **)(moby + 0xAC);
    if (func_L01_0056B748(vars) != 0) {
        s32 t = (func_L01_0056A718(vars, -1) == 0);
        complete = t;
    }
    return complete;
}
