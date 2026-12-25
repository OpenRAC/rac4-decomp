/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 func_L00_00773AA0(s32, s32);
extern s32 mp_session;

/* Disposes of the lobby, clears the global pointer and returns the old lobby address. */
s32 mp_lobby_detach(void) {
    s32 lobby;

    func_L00_00773AA0(mp_session, 2);
    lobby = mp_session;
    mp_session = 0;
    return lobby;
}
