/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_chat_log_wrapped;
extern s32 mp_chat_log_next;
extern s32 mp_chat_log[];

/* Gets chat log line index, counting from the oldest, and returns its two words, name and text
   through the optional pointers. Returns 0 when there is no such line. */
s32 mp_chat_log_get(s32 index, s32 *out_first, s32 *out_second, void **out_name, void **out_text) {
    s32 found = 0;
    s32 slot = -1;
    u8 *entry;
    if (mp_chat_log_wrapped != 0 && index < 0x40) {
        slot = (mp_chat_log_next + index) % 64;
    } else if (index < mp_chat_log_next) {
        slot = index;
    }
    if (slot >= 0) {
        entry = (u8 *)mp_chat_log + slot * 0x68;
        found = 1;
        if (out_first != 0) *out_first = *(s32 *)entry;
        if (out_second != 0) *out_second = *(s32 *)(entry + 4);
        if (out_name != 0) *out_name = entry + 8;
        if (out_text != 0) *out_text = entry + 0x58;
    }
    return found;
}
