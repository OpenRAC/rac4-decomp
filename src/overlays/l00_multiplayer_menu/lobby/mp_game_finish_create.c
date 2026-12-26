#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;
/* Clears the second byte of the lobby's game object, which marks a create as pending. */
void mp_game_finish_create(void) {
    (*(s8 *)((u8 *)((*(void **)((u8 *)mp_session + 0x48))) + 1)) = 0;
}
