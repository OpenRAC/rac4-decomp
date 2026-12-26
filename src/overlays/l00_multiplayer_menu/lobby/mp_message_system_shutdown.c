#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_session;

u8 mp_message_types_initialized = 0;

/* Clear two words of the object the global points at, and a flag byte. */
void mp_message_system_shutdown(void) {
    (*(s32 *)((u8 *)mp_session + 0x24)) = 0;
    (*(s32 *)((u8 *)mp_session + 0x20)) = 0;
    mp_message_types_initialized = 0;
}
