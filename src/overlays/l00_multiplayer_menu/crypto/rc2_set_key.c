/* cflags: @ee29 -O3 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void libc_memcpy(u8 *, u8 *, s32, s32);
extern u8 rc2_default_key[];
extern u8 rc2_pi_table[];

/* Expands an RC2 key of up to 128 bytes into the 64-word schedule, limited to the given
   effective bits (0 means 1024). A negative length uses a built-in one-byte default. */
void rc2_set_key(s16 *schedule, s32 key_len, u8 *key, s32 effective_bits) {
    u8 buf[0x80];
    s32 bits = effective_bits;
    s32 effective_bytes;
    s32 i;
    s32 j;
    s32 sh;
    u32 mask;
    u32 clear;

    if (key_len < 0) {
        key_len = 1;
        key = rc2_default_key;
    } else {
        key_len = (key_len < 0x81) ? key_len : 0x80;
    }
    if (bits == 0) {
        bits = 0x400;
    }
    effective_bytes = (bits + 7) / 8;
    sh = (effective_bytes << 3) - 8;
    mask = 0xFF << (bits - sh);
    clear = ~mask;
    libc_memcpy(buf, key, key_len, mask);
    for (i = key_len; i < 0x80; i++) {
        buf[i] = rc2_pi_table[(buf[i - 1] + buf[i - key_len]) & 0xFF];
    }
    j = 0x80 - effective_bytes;
    buf[j] = rc2_pi_table[buf[j] & clear];
    for (i = 0x7F - effective_bytes; i >= 0; i--) {
        buf[i] = rc2_pi_table[buf[i + 1] ^ buf[i + effective_bytes]];
    }
    for (i = 0; i < 0x80; i += 2) {
        s16 *op = schedule + i / 2;
        *op = buf[i] | (buf[i + 1] << 8);
    }
}
