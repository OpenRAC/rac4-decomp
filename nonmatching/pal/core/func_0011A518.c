/* cflags: -fno-opt-stack */
/* PAL near miss. BYTES 62/184 (19 words differ).
 * Check: python3 tools/check_func.py --version pal func_0011A518 nonmatching/pal/core/func_0011A518.c --diff */
#include "common.h"
#include "vu0.h"

static __inline__ u64 pcpyh_asm(u64 value) {
    u64 out;
    __asm__("pcpyh %0, %1" : "=r"(out) : "r"(value));
    return out;
}
static __inline__ vu0_q dup_asm(u64 value) {
    vu0_q out;
    __asm__("pcpyld %0, %1, %1" : "=r"(out) : "r"(value));
    return out;
}

void *func_0011A518(void *dst, s32 value, u32 size) {
    u8 *s = (u8 *)dst;

    if (size >= 8 && ((u32)dst & 0xF) == 0) {
        u64 *aligned = (u64 *)dst;
        u32 byte = value & 0xFF;
        u64 buffer = byte;
        vu0_q wide;

        buffer = (buffer << 8) | byte;
        buffer = pcpyh_asm(buffer);
        if (size >= 0x20) {
            wide = dup_asm(buffer);
            do {
                *(vu0_q *)aligned = wide;
                size -= 0x20;
                aligned += 2;
                *(vu0_q *)aligned = wide;
                aligned += 2;
            } while (size >= 0x20);
        }
        while (size >= 8) {
            *aligned++ = buffer;
            size -= 8;
        }
        s = (u8 *)aligned;
    }
    while (size--) {
        *s++ = value;
    }
    return dst;
}
