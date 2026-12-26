#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Calls the optional hook `net_player_leave_callback_short`, then clears the record at record when its id does not match the current table entry. */
extern void (*net_player_leave_callback_short)();
extern u8 online_session_state[];
extern s32 net_retained_client_get_id(void);
extern u8 net_retained_client_is_set(void);

/* Calls the optional handler at `net_player_leave_callback_short`, then empties a player's record (id set to -1) unless
   its id is one that is still current. */
void net_player_record_release(void *record) {
    s32 id;
    u8 *state;

    if (net_player_leave_callback_short != NULL) {
        net_player_leave_callback_short();
    }
    id = *(s32 *)record;
    state = online_session_state;
    if ((*(s32 *)(state + 0x10) != id || *(s32 *)(state + 0x258) == 0) && (net_retained_client_is_set() == 0 || net_retained_client_get_id() != *(s32 *)record)) {
        *(s16 *)((u8 *)record + 0x8) = 0;
        *(s16 *)((u8 *)record + 0xA) = 0;
        *(s32 *)record = -1;
        *(s16 *)((u8 *)record + 0xE) = 0;
    }
}
