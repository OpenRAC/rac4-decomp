/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

s32 libc_memcpy(s32, s32, s32);
s32 libc_strlen(s32);

/* Copies length bytes (the whole string when 0) to out and returns the position after them. */
s32 xml_append(s32 out, s32 text, s32 length) {
    s32 var_s0;

    var_s0 = length;
    if (var_s0 == 0) {
        var_s0 = libc_strlen(text);
    }
    libc_memcpy(out, text, var_s0);
    return out + var_s0;
}
