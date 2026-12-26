#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* C adapted from the PAL twin func_L00_0077F880 */

typedef struct SessionListEntry {
    u8 pad0[0x18];
    s32 status;
    u8 pad1C[0x3BC - 0x1C];
    u8 is_last;
    u8 pad3BD[3];
} SessionListEntry;

typedef struct SessionList {
    u8 pad0[0x120];
    u8 x120;
    u8 pad121[0x176 - 0x121];
    u8 x176;
    u8 pad177;
    s32 capacity;
    s32 count;
    SessionListEntry *entries;
} SessionList;

typedef struct Glob {
    u8 pad0[0x64];
    SessionList *x64;
} Glob;

extern Glob *mp_session;
extern u8 D_00172436[];

/* Reply callback for one record of the session list request: appends it while there is room, and
   on the last record ends the wait. */
void mp_session_receive_list_entry(SessionListEntry *reply) {
    SessionList *session = mp_session->x64;

    if (session->x176 == 0) {
        return;
    }
    if (reply->status == 0) {
        if (session->count < session->capacity) {
            session->entries[session->count++] = *reply;
        }
    }
    if (reply->is_last != 0) {
        D_00172436[0] = 0;
        session->x120 = 0;
        session->x176 = 0;
    }
}
