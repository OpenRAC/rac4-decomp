#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x618]; u8 ladder_read_pending; u8 pad2[3]; u8 *ladder_read_buffer; s32 ladder_read_status; } OnlineSessionState;
extern OnlineSessionState online_session_state;
typedef struct { u8 d[0x190]; } LadderStatsBlock;

// Copies the 0x190-byte block at arg0 + 0x20 to the buffer at `online_session_state`.f61C, then stores arg0's word at 0x18 to f620.
void net_on_ladder_read_reply(u8 *arg0) {
    online_session_state.ladder_read_pending = 0;
    *(LadderStatsBlock *)online_session_state.ladder_read_buffer = *(LadderStatsBlock *)(arg0 + 0x20);
    online_session_state.ladder_read_status = *(s32 *)(arg0 + 0x18);
}
