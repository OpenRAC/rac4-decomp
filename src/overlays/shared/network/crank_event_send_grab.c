#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *moby_guber_event_new(void *a, s32 b, s32 c);
extern void func_006A9B38(void *a, void *b, s32 n);
extern s32 level_game_time[];

/* from rac3-decomp's func_L40_0041B770 */
void crank_event_send_grab(void *moby, s32 type) {
    s32 buf[2];
    void *msg;
    if (type == -1) {
        msg = ((void *(*)(void *, s32, s32, s32))moby_guber_event_new)(moby, 1, 0, 250);
    } else {
        msg = ((void *(*)(void *, s32, s32, s32))moby_guber_event_new)(moby, 1, 0, -1);
    }
    buf[0] = type;
    func_006A9B38(msg, &buf[0], 4);
    buf[1] = level_game_time[0];
    func_006A9B38(msg, &buf[1], 4);
}
