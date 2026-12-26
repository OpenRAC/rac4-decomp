#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 libc_memset(void *, s32, s32);
s32 libc_strlen(s32);
void text_to_utf8_n_mp(void *, s32, s32);
void net_file_request_set_state(void *, s32);

// Initialize a text record: clear the 0xAC-byte buffer at +0x20, store the text
// in it (`text_to_utf8_n_mp` with its length), record the five words at +0xBC,
// +0x14, +0x18, +0xCC and +0xD0, then run `net_file_request_set_state` with 5.
void net_file_request_download(void *object, s32 text, s32 value_bc, s32 value_14, s32 value_18, s32 value_cc, s32 value_d0) {
    void *buffer = (u8 *)object + 0x20;
    libc_memset(buffer, 0, 0xAC);
    text_to_utf8_n_mp(buffer, text, libc_strlen(text));
    *(s32 *)((u8 *)object + 0xBC) = value_bc;
    *(s32 *)((u8 *)object + 0x14) = value_14;
    *(s32 *)((u8 *)object + 0x18) = value_18;
    *(s32 *)((u8 *)object + 0xCC) = value_cc;
    *(s32 *)((u8 *)object + 0xD0) = value_d0;
    net_file_request_set_state(object, 5);
}
