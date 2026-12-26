#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Ctx {
    u8 x0;
    u8 pad1[0xF];
    s32 x10;
    s32 x14;
    u8 pad18[0x4];
    u8 x1C;
} Ctx;

extern s32 net_get_last_result(void);
extern void net_run_wait_update_callback_pal(void);
extern s64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);

// wait loop twin
s32 mp_buddies_wait_request(u8 *st) {
    Ctx *c;
    u8 *g;
    s32 ok;

    c = mp_session_pal;
    ok = 1;
    if (st[8] != 0) {
        g = (u8 *)&online_session_state_pal;
        do {
            if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
                c->x10 = 1;
                if (c->x14 == 0) {
                    c->x14 = 1;
                }
                ok = 0;
            }
            c->x1C = 1;
            net_run_wait_update_callback_pal();
            c->x1C = 0;
            if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(st + 0xC) <= 15000) {
                continue;
            }
            ok = 0;
            break;
        } while (st[8] != 0);
    }
    st[8] = 0;
    return ok;
}
