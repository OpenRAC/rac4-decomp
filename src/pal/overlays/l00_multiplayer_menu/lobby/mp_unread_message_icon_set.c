#include "common.h"
#include "names/pal/levels.h"

void *D_00220AD8 = 0;

/* Replaces the current owner, notifying the old and new owners. */
void *mp_unread_message_icon_set(void *object)
{
    void *previous = D_00220AD8;

    if (previous != 0) {
        (*(void (**)(void *, s32, s32))((u8 *)*(void **)((u8 *)previous + 0x58) + 0x20))(previous, 1, 0);
    }
    if (object != 0) {
        (*(void (**)(void *, s32, s32))((u8 *)*(void **)((u8 *)object + 0x58) + 0x20))(object, 1, 0);
    }
    D_00220AD8 = object;
    return previous;
}
