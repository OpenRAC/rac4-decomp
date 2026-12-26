/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_lobby_host_time;

/* Returns whether the host slot's last-heard time is not -1. */
s32 mp_lobby_host_time_is_set(void) {
    return mp_lobby_host_time != -1;
}
