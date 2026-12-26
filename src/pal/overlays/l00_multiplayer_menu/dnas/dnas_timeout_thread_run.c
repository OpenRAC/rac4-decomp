/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D5B50. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct DnasSession {
    u8 pad0[0x106C8];
    s32 x106C8;
    u8 pad106CC[0x106D8 - 0x106CC];
    s32 x106D8;
    u8 pad106DC[0x106F8 - 0x106DC];
    s32 x106F8;
} DnasSession;

extern DnasSession D_L00_004885B0;
extern s32 get_thread_id(void);
extern s32 func_L00_005662C0(s32);
extern s32 wait_sema(s32);
extern void signal_sema(s32);
extern s32 func_L00_004EFC10(void);

s32 dnas_timeout_thread_run(void) {
    DnasSession *g;

    if (func_L00_005662C0(get_thread_id()) < 0) {
        return 0;
    }
    g = &D_L00_004885B0;
    for (;;) {
        wait_sema(g->x106D8);
        wait_sema(g->x106C8);
        g->x106F8 = 1;
        signal_sema(g->x106C8);
        func_L00_004EFC10();
    }
}
