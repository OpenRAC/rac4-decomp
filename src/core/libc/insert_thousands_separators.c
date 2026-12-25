/* cflags: -fno-opt-stack -mcheck-zero-division */
#include "common.h"
#include "names/core.h"

extern void libc_memcpy(u8 *, u8 *, s32);

// Writes the digits between start and end backwards into a stack buffer, inserting commas every three digits, then copies the text out.
u32 insert_thousands_separators(u32 out, u32 start, u32 end, s32 *out_length) {
    s32 n;
    s32 s0;
    s32 digit_count;
    s32 group_size;
    u32 p;
    u8 *dst;
    s8 v1;
    u8 c;
    s32 sp[4];
    u8 *buf;

    n = end - start;
    s0 = n + 0xA;
    buf = __builtin_alloca(s0);
    digit_count = 0;
    dst = buf + s0 - 1;
    if (out == 0) {
        return 0;
    }
    if (start == 0) {
        return 0;
    }
    if (end == 0) {
        return 0;
    }
    p = start;
    sp[0] = 0;
    sp[1] = end;
    if (end >= p) {
        for (;;) {
            v1 = *(s8 *)p;
            switch (v1) {
            case 0x2E:
                sp[1] = p;
                if (sp[0] == 0) {
                    sp[0] = 1;
                }
                break;
            case 0x45:
            case 0x65:
                sp[0] = 2;
                break;
            }
            p += 1;
            if (end < p || sp[0] == 2) {
                break;
            }
        }
    }
    if (sp[0] == 2) {
        return start;
    }
    p = end;
    if (start < p) {
        group_size = 3;
        do {
            *dst = *(u8 *)p;
            dst -= 1;
            if ((u32)sp[1] >= p) {
                if (digit_count % group_size == 0 && digit_count != 0) {
                    *dst = 0x2C;
                    s0 += 1;
                    dst -= 1;
                }
                digit_count += 1;
            }
            p -= 1;
        } while (start < p);
    }
    c = *(u8 *)p;
    s0 -= 0xA;
    *dst = c;
    libc_memcpy((u8 *)out, dst, s0);
    *out_length = s0;
    return out;
}
