#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void (*net_player_join_callback_short)(void);

// If the callback `net_player_join_callback_short` is set, call it and set the halfword at +0xE to 1;
// otherwise set that halfword to 0.
void net_player_record_spawn(void *object) {
    if (net_player_join_callback_short != 0) {
        net_player_join_callback_short();
        *(s16 *)((u8 *)object + 0xE) = 1;
        return;
    }
    *(s16 *)((u8 *)object + 0xE) = 0;
}
