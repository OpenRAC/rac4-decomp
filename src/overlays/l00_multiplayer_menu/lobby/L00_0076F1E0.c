#include "common.h"
#include "names/level_00.h"
extern void *mp_session;
/* Clears the second byte of the lobby's game object, which marks a create as pending. */
void func_L00_0076F1E0(void) {
    (*(s8 *)((u8 *)((*(void **)((u8 *)mp_session + 0x48))) + 1)) = 0;
}
