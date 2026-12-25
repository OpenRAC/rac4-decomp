#include "common.h"

/* Stores a player id at +0x264 of the screen. The name argument is not used. */
void func_L00_00739E80(void *menu, s32 player_id, const char *unused) {
    *(s32 *)((u8 *)menu + 612) = player_id;
}
