/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004B3E10 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"


typedef struct {
    u8 pad0[0x418];
    s32 thread_id;             /* 0x418 */
    u8 pad41c[0x106C8 - 0x41C];
    s32 h106C8;           /* 0x106C8 */
    s32 pad106CC;
    s32 h106D0;           /* 0x106D0 */
    u8 pad106D4[0x106F4 - 0x106D4];
    s32 f106F4;           /* 0x106F4 */
    u8 pad106F8[0x10728 - 0x106F8];
    s32 (*interrupt)(void);      /* 0x10728 */
} S_004B3E10;
extern s32 dnas_initialized;
extern S_004B3E10 dnas_session;
extern s32 dnas_waiting_for_request(void);
extern s32 dnas_waiting_for_followup(void);
extern s32 func_00126AA0(s32, s32 *);
extern s32 func_00126BE0(s32 a0);
extern void func_00126BC0(s32 a0);
extern s32 func_00126BF0(s32);

/* Asks the running operation to stop: marks the abort flag, and either interrupts the transport
   or checks the server state is 2. Returns 0, -8 when not initialized or -6 on a failed
   interrupt. */
s32 dnas_abort(void) {
    s32 thread_info[12];
    s32 result;

    if (dnas_initialized == 0) {
        return -8;
    }
    if (dnas_waiting_for_request() > 0 || dnas_waiting_for_followup() > 0) {
        result = func_00126AA0(dnas_session.thread_id, thread_info);
        if (result < 0) {
            return result;
        }
        if (thread_info[0] != 2) {
            return -6;
        }
        func_00126BE0(dnas_session.h106C8);
        dnas_session.f106F4 = 1;
        func_00126BC0(dnas_session.h106C8);
        return 0;
    }
    func_00126BE0(dnas_session.h106C8);
    dnas_session.f106F4 = 1;
    func_00126BC0(dnas_session.h106C8);
    if (func_00126BF0(dnas_session.h106D0) >= 0 && dnas_session.interrupt() < 0) {
        return -6;
    }
    return 0;
}
