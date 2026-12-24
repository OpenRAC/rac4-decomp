/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Stream Stream;
typedef struct Sink Sink;
typedef struct {
    u8 pad0[0x5C];
    void (*f5C)(Sink *, s32, s32, s32, f32, f32, f32, f32, s32, s32, f32);
    void (*f60)(Sink *, s32, s32, s32, s32, s32, s32, s32, s32);
} SinkCalls;
struct Sink { SinkCalls *f0; };
typedef struct { u8 pad0[0x60]; s32 (*f60)(Stream *); u8 pad64[0x10]; s32 (*f74)(Stream *); } StreamCalls;
struct Stream {
    s32 f0, f4, f8;
    u8 padC[0xC];
    f32 f18, f1C, f20, f24, f28;
    s32 f2C, f30, f34;
    u8 pad38[0x48];
    Sink **f80;
    u8 pad84[0x1C];
    s32 fA0;
    u8 padA4[0xC];
    StreamCalls *fB0;
    s32 fB4, fB8, fBC;
    s32 *fC0;
    s32 fC4, fC8, fCC;
    u8 padD0[0x10];
    s32 *fE0;
};

extern char D_0019E698[];
extern void func_01F0C090(char *, s32);

static inline s32 first(Stream *s) { return s->fB0->f60(s); }
static inline s32 current(Stream *s) { return s->fB0->f74(s); }

/* Reports the stream to its owner: first the totals with the share that is buffered, then each buffered block in turn. */
void func_01F0AF04(Stream *s)
{
    Sink *sink = *s->f80;
    s32 a;
    s32 b;
    f32 share;
    s32 count;
    s32 i;

    if (sink == NULL) {
        func_01F0C090(D_0019E698, 0xB0);
    }
    a = s->f2C;
    b = s->f30;
    if (s->f8 != 0) {
        a = s->fB8;
        b = s->fB4;
    }
    share = 0.0f;
    if (s->fCC > 0) {
        f32 done = current(s) + 1.0f;
        f32 most = s->fC4;
        f32 have = s->fCC;
        most = most <= have ? most : have;
        share = done / most;
    }
    sink->f0->f5C(sink, s->f4, a, b, s->f18, s->f1C, s->f24, s->f28, s->fC8, s->fA0, share);
    if (s->fCC > 0) {
        count = s->fC8 < s->fCC ? s->fC8 : s->fCC;
        for (i = 0; i < count; i++) {
            s32 last = i + first(s) == current(s);

            sink->f0->f60(sink, s->fE0[i + first(s)], s->f34, s->fC0[i + first(s)], i, last, s->f2C, s->f30, s->fA0);
        }
    }
}
