/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad[0x50];
} Type1;

typedef struct {
    u8 pad0[0x184];
    Type1 *f184;
    u8 pad188[0x14];
    u16 f19C;
    u16 f19E;
    u16 f1A0;
    u16 f1A2;
    u16 f1A4;
} Type2;

typedef struct {
    void *f0;
    s32 f4;
} Type3;

typedef struct {
    Type3 f0[8];
    s32 f40;
    s32 f44;
} Type4;

extern s32 func_01EA9828(u8 *arg0, s32 arg1);
extern s32 func_01EA9888(u8 *p, u32 v);
extern s32 func_01EABC68(u32 *out);
extern s32 func_01EB8E98(s32 arg0, s32 arg1);
extern s32 func_01EBAE58(void *state, void *peer, u16 key, void *spans);

/* Packs a 6-byte message with a timestamp and header and sends it to the target peer if valid. */
s32 func_01EBCB40(Type2 *arg0) {
    Type4 spans;
    u8 buf[6];
    u32 val;
    u8 *b = buf;
    u8 *p;

    if (arg0->f1A2 >= arg0->f19C) {
        return 0xD4E6;
    }
    if (arg0->f1A2 == arg0->f1A4) {
        return 0xD4E6;
    }
    if (arg0->f1A4 == 0xFFFE) {
        return 0;
    }
    p = b + 2;
    func_01EABC68(&val);
    func_01EA9888(p, val);
    func_01EA9828(b, func_01EB8E98(0xF, 6));
    spans.f44 = 0;
    spans.f40 = 0;
    spans.f0[spans.f44].f0 = b;
    spans.f0[spans.f44].f4 = 6;
    spans.f40 += 6;
    spans.f44++;
    return func_01EBAE58(arg0, &arg0->f184[arg0->f1A2], 0xF000, &spans);
}
