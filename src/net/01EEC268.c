/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_01EEBEA4(s32, s32);

/* Sets the state of a stream. */
static inline s32 set_state(s32 stream, s32 state) {
    return func_01EEBEA4(stream, state);
}

/* Sets the stream to state 13. */
s32 func_01EEB9CC(s32 a0) {
    return set_state(a0, 0xD);
}

typedef struct Type1_01EEB9E8 Type1_01EEB9E8;
typedef struct {
    char _p0[0x3C];
    void (*f3C)(Type1_01EEB9E8 *);
    void (*f40)(Type1_01EEB9E8 *);
    char _p44[0xC];
    void (*f50)(Type1_01EEB9E8 *);
} Vt_01EEB9E8;
struct Type1_01EEB9E8 {
    Vt_01EEB9E8 *f0;
    char _p4[0x1C];
    void *f20;
    char _p24[0x51C];
    s32 f540;
    char _p544[0x8154];
    s32 f8698;
    s32 f869C;
    s32 f86A0;
};

extern void func_01F0C090(char *, s32);
extern char D_0019B870[];
extern s32 func_01EED598(void);
extern s32 func_01EEA9A8(Type1_01EEB9E8 *);
extern s32 func_01EEAB08(Type1_01EEB9E8 *);
extern void func_01EED528(s32 arg0);
extern void func_01EEAF24(Type1_01EEB9E8 *);
extern void func_01EF0C1C(void *a0);

/* Asserts f20, returns if func_01EED598() is set, polls by f8698, runs methods 0x3C/0x40 (code 9 unless f869C is 200 or 0x12E), calls func_01EEAF24 on 0x12E; past 0xE10 counts reports code 2, else method 0x50. */
void func_01EEB9E8(Type1_01EEB9E8 *o) {
    s32 r;

    if (o->f20 == 0) {
        func_01F0C090(D_0019B870, 0x4CF);
    }
    if (func_01EED598() != 0) {
        return;
    }
    if (o->f8698 != 0) {
        r = func_01EEA9A8(o);
    } else {
        r = func_01EEAB08(o);
    }
    if (r != 0) {
        o->f0->f3C(o);
        if (o->f869C != 200 && o->f869C != 0x12E) {
            func_01EED528(9);
        }
        o->f0->f40(o);
        if (o->f869C == 0x12E) {
            r = 0;
            func_01EEAF24(o);
        }
        func_01EF0C1C(&o->f540);
    }
    if (o->f86A0 > 0xE10) {
        func_01EED528(2);
        return;
    }
    o->f86A0++;
    if (r != 0) {
        o->f0->f50(o);
        func_01EEBEA4(o, 1);
    }
}

/* Sets the stream to state 12. */
s32 func_01EEBC38(s32 a0) {
    return set_state(a0, 0xC);
}

typedef struct Source_01EEBC70 {
    u8 pad0[8];
    struct {
        u8 pad0[0x24];
        s32 (*f24)(struct Source_01EEBC70 *, s32, s32);
        u8 pad28[0x14];
        s32 (*f3C)(struct Source_01EEBC70 *);
    } *f8;
} Source_01EEBC70;

typedef struct Stream_01EEBC70 {
    struct {
        u8 pad0[0x4C];
        s32 (*f4C)(struct Stream_01EEBC70 *);
    } *f0;
    u8 pad4[0x14];
    s32 f18;
    s32 f1C;
    Source_01EEBC70 *f20;
    s32 f24;
} Stream_01EEBC70;

/* Opens the source of a stream and starts it, or sets the error that the step gave. The do while (0) keeps the last call
 * a call: written plainly it becomes a jump. */
void func_01EEBC70(Stream_01EEBC70 *stream) {
    if (stream->f20->f8->f24(stream->f20, stream->f1C, stream->f24) == 0) {
        func_01EED528(15);
        return;
    }
    stream->f18 = 1;
    if (stream->f20->f8->f3C(stream->f20) == 0) {
        if (stream->f0->f4C(stream) == 0) {
            func_01EEBEA4(stream, 10);
            return;
        }
        func_01EEBEA4(stream, 7);
        return;
    } else {
        do {
            func_01EEBEA4(stream, 6);
        } while (0);
    }
}

/* Sets the stream to state 2. */
s32 func_01EEBDA0(s32 a0) {
    return set_state(a0, 2);
}

typedef struct Type1_01EEBDD4 Type1_01EEBDD4;
typedef struct { char _p0[0xC]; s32 (*fC)(Type1_01EEBDD4 *, void *, s32, s32 *); } Type2_01EEBDD4;
struct Type1_01EEBDD4 { char _p0[8]; Type2_01EEBDD4 *vt; };

/* Reads from the source of a stream; state 5 when something came, 4 when not, an error when it failed. */
void func_01EEBDD4(u8 *arg0) {
    s32 x = 0;
    Type1_01EEBDD4 *q = *(Type1_01EEBDD4 **)(arg0 + 0x20);
    s32 r = q->vt->fC(q, arg0 + 0x658, *(s32 *)(arg0 + 0x138), &x);
    *(s32 *)(arg0 + 0x1C) = r;
    if (r == 0) {
        func_01EED528(0x12);
        return;
    }
    if (x != 0) {
        func_01EEBEA4(arg0, 5);
    } else {
        func_01EEBEA4(arg0, 4);
    }
}

extern s32 func_01EEC260(void *arg0);
extern void func_01EEBB48(void *);
extern void func_01EEBD30(void *);
extern void func_01EEBDBC(void *);
extern void func_01EEBE54(void *);

/* Dispatches on the code from func_01EEC260 to one of the handlers; returns 1 only for the code that sets it. */
s32 func_01EEC268(void **arg0)
{
    s32 var_s1;
    s32 temp_v0;

    var_s1 = 0;
    temp_v0 = func_01EEC260(arg0);
    switch (temp_v0) {
    case 8:
        func_01F0C090(D_0019B870, 0x662);
        break;
    case 4:
        func_01EEBE54(arg0);
        break;
    case 1:
        func_01EEBDA0((s32)arg0);
        break;
    case 2:
        var_s1 = 1;
        func_01EEBDBC(arg0);
        break;
    case 3:
        func_01EEBDD4(arg0);
        break;
    case 5:
        func_01EEBC70(arg0);
        break;
    case 6:
        func_01EEBD30(arg0);
        break;
    case 10:
        func_01EEBB48(arg0);
        break;
    case 11:
        func_01EEBC38((s32)arg0);
        break;
    case 12:
        func_01EEB9CC((s32)arg0);
        break;
    case 13:
        func_01EEB9E8(arg0);
        break;
    case 0:
        func_01F0C090(D_0019B870, 0x65C);
        break;
    case 7:
        func_01F0C090(D_0019B870, 0x65F);
        break;
    case 9:
        func_01F0C090(D_0019B870, 0x665);
        break;
    case 0x7FFFFFFF:
        func_01F0C090(D_0019B870, 0x668);
        break;
    default:
        func_01F0C090(D_0019B870, 0x66B);
        break;
    }
    return var_s1;
}
