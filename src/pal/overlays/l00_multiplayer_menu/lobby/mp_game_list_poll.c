#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    u8 p0[0x14];
    u8 enabled;
    u8 p15[3];
    s32 interval;
    u8 p1c[4];
    u8 pending;
    u8 p21[3];
    s32 started;
} Type1;

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 mp_game_list_request_refresh(u8 *);

/* Start a pending timer or restart it after its response timeout. */
s32 mp_game_list_poll(Type1 *state)
{
    s32 result = 1;

    if (!state->pending) {
        if (state->enabled) {
            s32 now = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
            s32 started = state->started;
            s32 ready = 1;

            if (started >= 0) {
                s32 interval = state->interval;
                s32 elapsed = now - started;

                ready = elapsed < interval ? 0 : result;
            }
            if (ready) {
                result = mp_game_list_request_refresh((u8 *)state);
            }
        }
    } else {
        s32 now = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);

        if (now - state->started > 15000) {
            state->pending = 0;
            mp_game_list_request_refresh((u8 *)state);
            result = 0;
        }
    }

    return result;
}
