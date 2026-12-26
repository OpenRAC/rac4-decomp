#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void voice_roster_set(s32 arg0, s32 arg1);
s8 D_00220B08 = 0;

/* Calls `voice_roster_set`(0, 0), then clears the byte flag at 0x00220B08. */
void mp_lobby_menu_shutdown(void) {
    voice_roster_set(0, 0);
    D_00220B08 = 0;
}
