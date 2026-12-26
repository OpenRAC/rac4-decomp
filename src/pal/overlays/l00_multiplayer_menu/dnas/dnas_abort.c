/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    s32 status;
    u8 pad4[0x2C];
} ThreadInfo;

extern s32 dnas_initialized_l00;
extern u8 D_L00_004885B0[];
extern s32 dnas_waiting_for_request(void);
extern s32 dnas_waiting_for_followup(void);
extern s32 refer_thread_status(s32, void *);
extern s32 wait_sema(s32);
extern s32 signal_sema(s32);
extern s32 poll_sema(s32);

static inline void request_close(u8 *state)
{
    wait_sema(*(s32 *)(state + 0x106C8));
    *(s32 *)(state + 0x106F4) = 1;
    signal_sema(*(s32 *)(state + 0x106C8));
}

/* Asks the running operation to stop: marks the abort flag, and either interrupts the transport
   or checks the server state is 2. Returns 0, -8 when not initialized or -6 on a failed
   interrupt. */
s32 dnas_abort(void)
{
    ThreadInfo info;
    s32 status;


    if (!dnas_initialized_l00) return -8;
    if (dnas_waiting_for_request() > 0 || dnas_waiting_for_followup() > 0) {
        u8 *state = D_L00_004885B0;

        status = refer_thread_status(*(s32 *)(state + 0x418), &info);
        if (status < 0) return status;
        if (info.status != 2) return -6;
        request_close(state);
    } else {
        u8 *state = D_L00_004885B0;

        request_close(state);
        if (poll_sema(*(s32 *)(state + 0x106D0)) >= 0) {
            if ((*(s32 (**)(void))(state + 0x10728))() < 0) return -6;
        }
    }
    return 0;
}
