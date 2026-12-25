#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"

extern void func_0015A080(void);
extern void sce_gs_sync_v(s32 a);
extern void memcard_update(void);
extern s32 func_L00_005DCE80(s32 a);
s32 D_0021DDF8 = 0;

s32 func_L00_0075AC70(void) {
    s32 zero = 0;
    func_0015A080();
    sce_gs_sync_v(0);
    memcard_update();
    return ~func_L00_005DCE80(D_0021DDF8) < zero;
}
