/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x54];
    s32 unk54;
    u8 pad58[8];
} Type1;

typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buf[0x40];
} Md5;

typedef struct {
    u8 pad0[0x3C];
    union {
        u32 word;
        u16 half[2];
        u8 byte[4];
    } f3C;
    u8 pad40[8];
    u32 (*f48)(void);
    u32 f4C;
    u8 bytes[0x100];
    Type1 f150;
    Md5 f1B0;
} Type2;

extern u8 D_00199CE8__pal[];
extern void func_01EB1C20(s32 *);
extern void func_01EAE980(Type1 *);
extern void func_01EB1C60(Md5 *, u8 *, u32);
extern void func_01EAEA48(u8 *, u8 *, u32);
extern void *func_0011A518(void *, s32, u32);
extern void *func_0011A370(void *, const void *, u32);

/* Initialize the digest contexts and write the outgoing header. */
s32 func_01EDEB80__pal(Type2 *state, u8 *out)
{
    Md5 *f1B0 = &state->f1B0;
    Type1 *f150 = &state->f150;
    u8 *f70 = state->bytes + 0x20;
    u8 *p = state->bytes + 0x40;
    u8 *payload;
    u32 length;
    s32 total;

    func_01EB1C20((s32 *)f1B0->state);
    func_01EAE980(f150);
    func_0011A518(f70, 0, 0x20);
    func_0011A518(p, 0, 0x20);

    if (state->f4C == 0) {
        s32 i;

        out[0] = (u8)-128;
        out[1] = 0;
        payload = out + 2;
        payload[0] = 1;
        out[3] = 3;
        p = out + 0xE;
        out[6] = 3;
        out[0xA] = 16;
        out[4] = 0;
        out[5] = 0;
        out[7] = 0;
        out[8] = 0;
        out[9] = 0;
        out[0xB] = D_00199CE8__pal[0];
        out[0xC] = D_00199CE8__pal[1];
        out[0xD] = D_00199CE8__pal[2];
        i = 16;
        do {
            u32 v = state->f48();
            u32 part;
            p[--i] = v;
            part = v >> 8;
            p[--i] = part;
            part = v >> 16;
            p[--i] = part;
            part = v >> 24;
            p[--i] = part;
        } while (i != 0);

        __builtin_memcpy(state->bytes + 0x30, p, 0x10);
        p += 0x10;
        length = p - payload;
        total = p - out;
        out[1] = length;
    } else {
        u8 *dst = f70 + 4;
        u32 high;

        f70[0] = state->f3C.byte[3];
        high = state->f3C.half[1];
        state->bytes[0x21] = high;
        state->bytes[0x22] = state->f3C.word >> 8;
        state->bytes[0x23] = state->f3C.byte[0];
        while (dst < p) {
            u32 v = state->f48();
            u32 part;
            *dst++ = v;
            part = v >> 8;
            *dst++ = part;
            part = v >> 16;
            *dst++ = part;
            part = v >> 24;
            *dst++ = part;
        }

        out[1] = 3;
        out[0] = 0x16;
        payload = out + 5;
        p = out + 0x2C;
        out[2] = 0;
        out[3] = 0;
        out[4] = 0;
        payload[0] = 1;
        out[9] = 3;
        out[6] = 0;
        out[7] = 0;
        out[8] = 0;
        out[0xA] = 0;
        __builtin_memcpy(out + 0xB, f70, 0x20);
        out[0x2B] = state->f4C;
        func_0011A370(p, (u8 *)state + (0x70 - state->f4C), state->f4C);
        p += state->f4C;

        *p++ = 0;
        *p++ = 2;
        *p++ = D_00199CE8__pal[1];
        *p++ = D_00199CE8__pal[2];
        *p++ = 1;
        *p++ = 0;
        length = p - payload;
        total = p - out;
        out[4] = length;
        out[3] = length >> 8;
        length -= 4;
        out[8] = length;
        out[7] = length >> 8;
        length += 4;
    }

    func_01EB1C60(f1B0, payload, length);
    func_01EAEA48((u8 *)f150, payload, length);
    return total;
}
