#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct { int words[9]; } MpLadderPosition;
typedef struct { char pad[0x14]; char position_pending; char pad2[0x23]; MpLadderPosition position; } MpLadderPositionState;
typedef struct { char pad[0x50]; MpLadderPositionState *ladder; } MpLadderPositionLobby;
extern MpLadderPositionLobby *mp_session;
/* Clears the flag and copies the supplied record. */
void mp_ladder_get_position_reply(MpLadderPosition *arg0) {
    MpLadderPositionState *p = mp_session->ladder;
    p->position_pending = 0;
    p->position = *arg0;
}
