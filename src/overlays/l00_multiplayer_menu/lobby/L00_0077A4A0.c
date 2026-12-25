#include "common.h"
#include "names/level_00.h"

/* C adapted from the PAL twin func_L00_0077F880 */

typedef struct Rec {
    u8 pad0[0x18];
    s32 x18;
    u8 pad1C[0x3BC - 0x1C];
    u8 x3BC;
    u8 pad3BD[3];
} Rec;

typedef struct Mgr {
    u8 pad0[0x120];
    u8 x120;
    u8 pad121[0x176 - 0x121];
    u8 x176;
    u8 pad177;
    s32 x178;
    s32 x17C;
    Rec *x180;
} Mgr;

typedef struct Glob {
    u8 pad0[0x64];
    Mgr *x64;
} Glob;

extern Glob *mp_session;
extern u8 D_00172436[];

/* Reply callback for one record of the session list request: appends it while there is room, and
   on the last record ends the wait. */
void func_L00_0077A4A0(Rec *reply) {
    Mgr *session = mp_session->x64;

    if (session->x176 == 0) {
        return;
    }
    if (reply->x18 == 0) {
        if (session->x17C < session->x178) {
            session->x180[session->x17C++] = *reply;
        }
    }
    if (reply->x3BC != 0) {
        D_00172436[0] = 0;
        session->x120 = 0;
        session->x176 = 0;
    }
}
