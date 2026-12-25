/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

extern s32 net_server_clock;

/* Stores time in `net_server_clock`, probably the synchronized server time. */
void func_01EABCD0(s32 time) {
    net_server_clock = time;
}
