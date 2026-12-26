/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s8 mp_message_types_initialized;
extern void *mp_session_pal;

void mp_message_system_shutdown(void) {
    *(s32 *)((u8 *)mp_session_pal + 0x24) = 0;
    *(s32 *)((u8 *)mp_session_pal + 0x20) = 0;
    mp_message_types_initialized = 0;
}