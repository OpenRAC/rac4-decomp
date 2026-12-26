#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x11D], f11D, f11E, f11F, f120; } MenuRequestFlags;
typedef struct { u8 pad[0x1D], f1D; u8 pad2[0x46]; MenuRequestFlags *f64; } Type2;
typedef struct { u8 pad[12]; s32 fC; u8 pad2[0x2C5]; u8 f2D5, f2D6; } OnlineSession;
extern Type2 *mp_session;
extern OnlineSession online_session_state[];
/* Updates menu request flags for a nonzero command. */
void mp_session_connect_reply(s32 command)
{
    Type2 *state = mp_session;
    MenuRequestFlags *flags = state->f64;
    if (state->f1D == 0 && command != 0) {
        online_session_state->f2D5 = 1;
        if (flags->f11D != 0) {
            flags->f11E = 1;
            flags->f11D = 0;
            online_session_state->fC = command;
        } else if (flags->f11F != 0) {
            flags->f120 = 1;
            flags->f11F = 0;
            online_session_state->fC = command;
            online_session_state->f2D6 = 1;
        }
    }
}
