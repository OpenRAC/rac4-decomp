/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: BYTES 59/824 (29 words differ).
 *
 * Stopped after 16 compiled variants. Best stock result: p14.c, BYTES 59/824 (29 words); p16.c ties with an extra profile flag. Candidate initializes both digest contexts and emits the two outgoing-header forms. Reusing the +0x90 pointer as the outgoing cursor and using the direct +0x80 copy destination recovered the eight-save PAL frame; a late initial counter assignment and non-const external byte-table declaration recovered the 824-byte extent. Updating the two callback byte loops through shifting locals improved the measured result. Retail still interleaves three early byte stores differently, reloads the header halfword with LHU instead of LBU, uses independent shifts in both callback bodies, and decrements/restores the length in its saved register around the inner-length header stores.
 *
 * p14-relocs.json records stock PAL main 7/9 positional references. The only mismatches are the two table references, at +0xA0 and +0x284, that read the same physical PAL row 00199CE8. Temporarily adding that address for the provisional identity D_00199C68 in memory yields 9/9; no table mutation was made. Resolve the canonical identity with an independent corresponding source or image before adding a binding. The branch at +0x74 uses a valid zero/nonzero length split; on the nonzero path, require the state session length to fit the 32-byte backing region at +0x50 and the output capacity to cover 50 + that length. The only direct caller passes a 0x800-byte output at state+0x424 and uses the returned byte count. Sibling 01EDEEB8 and PAL constructor 01EDF5C0 corroborate the no-argument +0x48 callback and initialized 0xC24-byte state. The scratch digest structures mirror providers; reconcile the shared interface before adoption.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01EDEB80 nonmatching/pal/net/func_01EDEB80.c --diff
 */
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

extern u8 D_00199C68[];
extern void func_01EB1C20(s32 *);
extern void func_01EAE980(Type1 *);
extern void func_01EB1C60(Md5 *, u8 *, u32);
extern void func_01EAEA48(u8 *, u8 *, u32);
extern void *func_0011A518(void *, s32, u32);
extern void *func_0011A370(void *, const void *, u32);

/* Initialize the digest contexts and write the outgoing header. */
s32 func_01EDEB80(Type2 *state, u8 *out)
{
    Md5 *f1B0 = &state->f1B0;
    Type1 *f150 = &state->f150;
    u8 *f70 = state->bytes + 0x20;
    u8 *p = state->bytes + 0x40;
    u8 *payload;
    u8 *end;
    u32 length;
    s32 total;

    func_01EB1C20((s32 *)f1B0->state);
    func_01EAE980(f150);
    func_0011A518(f70, 0, 0x20);
    func_0011A518(p, 0, 0x20);

    if (state->f4C == 0) {
        u8 *dst;
        s32 i;

        out[0] = 0x80;
        out[1] = 0;
        payload = out + 2;
        payload[0] = 1;
        out[6] = 3;
        p = out + 0xE;
        out[0xA] = 16;
        out[3] = 3;
        out[4] = 0;
        out[5] = 0;
        out[7] = 0;
        out[8] = 0;
        out[9] = 0;
        out[0xB] = D_00199C68[0];
        out[0xC] = D_00199C68[1];
        out[0xD] = D_00199C68[2];
        i = 16;
        do {
            u32 v = state->f48();
            p[--i] = v;
            v >>= 8;
            p[--i] = v;
            v >>= 8;
            p[--i] = v;
            v >>= 8;
            p[--i] = v;
        } while (i != 0);

        __builtin_memcpy(state->bytes + 0x30, p, 0x10);
        p += 0x10;
        length = p - payload;
        total = p - out;
        out[1] = length;
    } else {
        u8 *dst = f70 + 4;

        f70[0] = state->f3C.byte[3];
        state->bytes[0x21] = state->f3C.half[1];
        state->bytes[0x22] = state->f3C.word >> 8;
        state->bytes[0x23] = state->f3C.byte[0];
        while (dst < p) {
            u32 v = state->f48();
            *dst++ = v;
            v >>= 8;
            *dst++ = v;
            v >>= 8;
            *dst++ = v;
            v >>= 8;
            *dst++ = v;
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
        *p++ = D_00199C68[1];
        *p++ = D_00199C68[2];
        *p++ = 1;
        *p++ = 0;
        length = p - payload;
        total = p - out;
        out[4] = length;
        out[3] = length >> 8;
        out[8] = length - 4;
        out[7] = (length - 4) >> 8;
    }

    func_01EB1C60(f1B0, payload, length);
    func_01EAEA48((u8 *)f150, payload, length);
    return total;
}
