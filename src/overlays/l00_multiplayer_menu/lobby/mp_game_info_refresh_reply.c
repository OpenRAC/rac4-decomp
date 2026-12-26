#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *mp_session;
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);

typedef struct { u8 b[0x1A0]; } Blob1;

/* Copies a 0x1A0-byte block into the state and records a timer value. */
void mp_game_info_refresh_reply(Blob1 *arg0) {
    u8 *p = *(u8 **)(mp_session + 0x48);
    p[4] = 0;
    *(Blob1 *)(p + 0xE4) = *arg0;
    *(s32 *)(p + 0xC) = func_0012FEB0(timer_get_ticks(), 0x24000);
    p[3] = 1;
}
