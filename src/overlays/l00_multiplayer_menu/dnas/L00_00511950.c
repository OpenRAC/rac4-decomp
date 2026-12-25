/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct {
    u8 pad0[0x106C8];
    s32 status_lock;
    u8 pad106CC[0x106D8 - 0x106CC];
    s32 alarm_signal;
    u8 pad106DC[0x106F8 - 0x106DC];
    s32 timed_out;
} DnasSession;
extern u8 dnas_session[];
extern s32 func_00126A90(void);
extern s32 func_L00_005662C0(s32);
extern s32 func_00126BE0(s32);
extern void func_00126BC0(s32);
extern s32 dnas_abort(void);

/* Run the DNAS timeout thread: wait for the alarm, then set the timeout flag and cancel the
 * login. Return 0 when the thread cannot be set up. */
s32 func_L00_00511950(void) {
    DnasSession *session;

    if (func_L00_005662C0(func_00126A90()) < 0) {
        return 0;
    }
    session = &dnas_session;
    for (;;) {
        func_00126BE0(session->alarm_signal);
        func_00126BE0(session->status_lock);
        session->timed_out = 1;
        func_00126BC0(session->status_lock);
        dnas_abort();
    }
}
