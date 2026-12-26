#include "common.h"
#include "names/levels.h"

s32 mp_channel_create(void *, void *, s32 *);
s32 mp_channel_join(void *, s32, s32, s32);
void mp_channel_settings_init(void *, s32, s32, s32);

// Build a request packet on the stack (kind 4, code 0x4A in slot 24) and send
// it with `mp_channel_create`. When that fails, or the +0xDC code is -0x3CE,
// follow up with `mp_channel_join` on the result. Returns the result.
s32 mp_channel_join_clan_chat(void *object, s32 param, s32 *out) {
    s32 packet[33];
    s32 *result_ptr;
    s32 result;
    mp_channel_settings_init(packet, 4, param, 0);
    result_ptr = (out != 0) ? out : &packet[32];
    packet[24] = 0x4A;
    result = mp_channel_create(object, packet, result_ptr);
    if ((result != 0) || (*(s32 *)((u8 *)object + 0xDC) == -0x3CE)) {
        result = mp_channel_join(object, *result_ptr, 0, 0);
    }
    return result;
}
