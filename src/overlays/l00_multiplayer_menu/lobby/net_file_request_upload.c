#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern s32 libc_strlen(u8 *);
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern void net_file_request_set_state(u8 *arg0, s32 arg1);
extern u8 *mp_session;

/* Stores the file name, the player's account id, a data buffer and size, and the completion
   callback in the request, then starts state 3 (create). */
void net_file_request_upload(u8 *request, u8 *name, s32 data, s32 size, s32 callback, s32 user_data) {
    s32 *account_id;

    account_id = *(s32 **)(mp_session + 0x34);
    libc_memset(request + 0x20, 0, 0xAC);
    text_to_utf8_n_mp((s32)(request + 0x20), (s32)name, libc_strlen(name));
    *(s32 *)(request + 0xBC) = *account_id;
    *(s32 *)(request + 0x14) = data;
    *(s32 *)(request + 0x18) = size;
    *(s32 *)(request + 0xCC) = callback;
    *(s32 *)(request + 0xD0) = user_data;
    net_file_request_set_state(request, 3);
}
