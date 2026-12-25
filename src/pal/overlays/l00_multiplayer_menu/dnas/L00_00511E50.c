/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D5B50. */
#include "common.h"

typedef struct S {
    u8 pad0[0x106C8];
    s32 x106C8;
    u8 pad106CC[0x106D8 - 0x106CC];
    s32 x106D8;
    u8 pad106DC[0x106F8 - 0x106DC];
    s32 x106F8;
} S;

extern S D_L00_004885B0;
extern s32 func_00126A90(void);
extern s32 func_L00_005662C0(s32);
extern s32 func_00126BE0(s32);
extern void func_00126BC0(s32);
extern s32 func_L00_004EFC10(void);

s32 func_L00_00511E50(void) {
    S *g;

    if (func_L00_005662C0(func_00126A90()) < 0) {
        return 0;
    }
    g = &D_L00_004885B0;
    for (;;) {
        func_00126BE0(g->x106D8);
        func_00126BE0(g->x106C8);
        g->x106F8 = 1;
        func_00126BC0(g->x106C8);
        func_L00_004EFC10();
    }
}
