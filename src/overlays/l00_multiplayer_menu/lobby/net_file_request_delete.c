/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 libc_memset(void *, s32, s32);
s32 libc_strlen(s32);
s32 text_to_utf8_n_mp(void *, s32, s32);
s32 net_file_request_set_state(void *, s32);

/* Clears the request's name block, stores the name, completion callback and user value, and
   starts state 4. */
void net_file_request_delete(void *request, s32 name, s32 callback, s32 user_data) {
    void *temp_s1;

    temp_s1 = (void *)((u32)request + 0x20);
    libc_memset(temp_s1, 0, 0xAC);
    text_to_utf8_n_mp(temp_s1, name, libc_strlen(name));
    *(s32 *)((u32)request + 0xCC) = callback;
    *(s32 *)((u32)request + 0xD0) = user_data;
    net_file_request_set_state(request, 4);
}
