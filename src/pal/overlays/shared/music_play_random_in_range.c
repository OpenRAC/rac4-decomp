#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

s32 D_0021EC88 = 0;
s32 D_0021EC8C = 0;
extern s16 D_00206A1E[];

s32 rand_int_pal(s32, s32);
void music_restart_track_pal(s32, s32, s32);
void music_request_track(s32, s32);

void music_play_random_in_range(s32 arg0, s32 arg1, s32 arg2) {
    s32 n;

    D_0021EC88 = arg0;
    D_0021EC8C = arg1 - arg0 + 1;
    n = rand_int_pal(arg0, arg1) * 2;
    if (D_00206A1E[0] != 0) {
        music_request_track(n, -1);
    } else {
        music_restart_track_pal(n, 1, 0x400);
    }
}
