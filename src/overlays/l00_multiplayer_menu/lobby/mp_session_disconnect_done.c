#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *mp_session;
extern u8 online_session_state_short[];

/* Clear flags on the object at 0x64 of a global one and on a global table. */
void mp_session_disconnect_done(void) {
    void *owner = mp_session;
    void *object = *(void **)((u8 *)owner + 0x64);
    u8 *table = online_session_state_short;

    (*(u8 *)((u8 *)object + 0x175)) = 0;
    (*(u8 *)((u8 *)object + 0x11E)) = 0;
    (*(u8 *)(table + 0x2D5)) = 0;
    (*(s32 *)(table + 0xC)) = 0;
}
