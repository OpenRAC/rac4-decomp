#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 net_lobby_state_set_defaults(s32, s32, s32);
extern s8 net_lobby_state_record_view[];
#define D_00173A30 (D_00173A30_[0])

/* Resets the record at `net_lobby_state_record` and would set its first byte if the reset reported failure,
   which it never does. Always returns 0. */
s32 net_lobby_state_reset(s32 a0) {
    if (net_lobby_state_set_defaults(1, 0xA, a0) == 0) {
        net_lobby_state_record = 1;
    }
    return 0;
}
