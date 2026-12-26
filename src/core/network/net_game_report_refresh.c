/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 net_game_get_world_id(void),net_game_get_status(void);
extern void net_game_report_clear_data(void);
typedef struct { u8 pad0[0x20]; s32 player_count; u8 pad24[0x46c]; s32 report_world_id, report_player_count; u8 pad498[0x174]; s32 report_game_status; } OnlineSessionState;
extern OnlineSessionState online_session_state;
/* Update the named fields of the shared record. */
void net_game_report_refresh(void)
{
    s32 first=net_game_get_world_id();
    OnlineSessionState *p=&online_session_state;
    p->report_world_id=first;
    p->report_game_status=net_game_get_status();
    p->report_player_count=p->player_count;
    net_game_report_clear_data();
}
