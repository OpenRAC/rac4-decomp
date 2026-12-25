#include "common.h"
#include "names/core.h"

extern void func_0015A050(void);
extern s32 sce_gs_sync_v(s32);
extern void func_L00_005D7530();
extern s32 func_L00_005DA580(s32);
s32 D_0021DD70 = 0;

/* Runs setup calls and returns whether func_L00_005DA580(D_0021DD70) is non-negative. */
s32 func_L00_00755DD8(void) {
    s32 zero;

    func_0015A050();
    zero = 0;
    sce_gs_sync_v(zero);
    func_L00_005D7530();
    return ~func_L00_005DA580(D_0021DD70) < zero;
}
