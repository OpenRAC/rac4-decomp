/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_slot_is_open(void *);
extern s32 net_slot_send_open(void *, s32);

// Sets the low nibble of the word at +0x24 to mode, clears +0x2C when mode < 3, then calls `net_slot_send_open` and flags +0x4 on success.
s32 net_slot_set_mode(void *slot, u32 mode, s32 out_id) {
    s32 temp_a1;
    s32 r;

    if (net_slot_is_open(slot) == 0) {
        return -0x15;
    }
    temp_a1 = *(s32 *)((u8 *)slot + 0x24);
    if ((temp_a1 & 0xF) == mode) {
        return 0;
    }
    *(s32 *)((u8 *)slot + 0x24) = (temp_a1 & ~0xF) | (mode & 0xF);
    if (mode < 3U) {
        *(s32 *)((u8 *)slot + 0x2C) = 0;
    }
    r = net_slot_send_open(slot, out_id);
    if (r == 0) {
        *(s32 *)((u8 *)slot + 0x4) = 1;
    }
    return r;
}
