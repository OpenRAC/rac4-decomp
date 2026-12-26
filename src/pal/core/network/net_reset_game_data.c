#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0;
    s32 create_data;
    u8 pad[0xAD0 - 0x8];
} Slot;

typedef struct {
    u8 pad0[0x195];
    u8 f195;
    u8 pad1[0x258 - 0x196];
    s32 local_match;
    u8 pad2[0x484 - 0x25C];
    s32 last_report_time;
    s32 game_report_requested;
    s32 last_game_report_time;
    u8 pad3[0x640 - 0x490];
    s32 f640;
} Profile;

extern void *libc_memset(void *, s32, s32);
extern u8 net_retained_client_is_set(void);
extern Profile online_session_state;
extern Slot net_player_records[];
extern u8 local_match_setup[];
u8 *D_0021DFE8__pal = 0;
s8 *D_0021E078__pal = 0;
s32 net_player_record_count = 0;

/* Reset profile state, clear the shared buffer and reset all ten slots. */
void net_reset_game_data(void)
{
    s32 i;

    if (net_retained_client_is_set() == 0) {
        D_0021DFE8__pal = 0;
        online_session_state.local_match = 0;
        D_0021E078__pal = 0;
    }
    libc_memset(local_match_setup, 0, 0x1C4);
    i = 9;
    do {
        net_player_records[i].create_data = 0;
    } while (--i >= 0);
    net_player_record_count = 0;
    online_session_state.last_game_report_time = 0;
    online_session_state.last_report_time = 0;
    online_session_state.f195 = 0;
    online_session_state.f640 = 0;
}
