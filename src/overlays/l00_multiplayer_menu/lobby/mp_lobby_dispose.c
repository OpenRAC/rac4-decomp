#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

s32 libc_memset(void *, s32, s32);
s32 func_15C728(s32);
s32 mp_lobby_release_storage(s32);
extern s32 mp_lobby_callback_table_short_view[];
#define D_211F68 (D_211F68_[0])

/* Clears the 0x168 bytes at `mp_lobby_callback_table_short`, calls func_15C728 and `mp_lobby_release_storage` with the lobby. */
void mp_lobby_dispose(s32 lobby) {
    libc_memset(&mp_lobby_callback_table_short, 0, 0x168);
    func_15C728(0);
    mp_lobby_release_storage(lobby);
}
