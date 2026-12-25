/* cflags: @ee32-040921 @eeas -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; s32 f4; } Type1;

/* Which sides a session has. */
typedef enum { MODE_0, MODE_1, MODE_2 } Mode1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} __attribute__((aligned(16))) Type2;

typedef struct {
    Mode1 f0;
    Type1 f4;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    void *f2C;
    u32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
} Type3;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    void *f1C;
    s32 f20[2];
    s32 f28[2];
    s32 f30;
    s32 f34[2];
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48[3];
    s32 f54[6];
    s32 f6C[9];
    s32 f90;
    s32 f94;
} Type4;

typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
    Type3 fC;
    s32 f64[7];
    Type1 f80;
    s32 f88[3];
    Type4 *f94[2];
    Type4 *f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
} Type5;

typedef struct {
    s32 f0[5];
    s32 (*f14)(s32, s32);
    s32 (*f18)(s32, s32, s32);
    s32 f1C[16];
    void (*f5C)(s32);
} Type6;

extern s32 D_00169544;
extern Type6 *D_001681A0;
extern void *func_0011A370(void *, const void *, u32);
extern s32 func_01EA6D50(void *);
extern s32 func_01EA75F8(void **, Type1, s32, Type2 *);
extern void func_01EA8B78(Type1 *);
extern s32 func_01EA9550(void **, u64);
extern s32 func_01EAB270(void *);
extern s32 func_01EC49F0(Type5 *);
extern s32 func_01EC4E30(s32 *, Mode1, s32, s32);
extern Type5 *func_01EC5248(u32);

/* Stores the callbacks of a session and the value they get. */
static __inline__ void set_callbacks(Type5 *session, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    session->fA4 = a;
    session->fA8 = b;
    session->fAC = c;
    session->fB8 = d;
    session->fB0 = e;
    session->fB4 = f;
    session->fA0 = g;
    session->fBC = h;
}

/* Opens a session as its settings say: makes the record, copies the settings and callbacks into it, resets its two
   connections and connects the one that this side needs. Returns 0 or an error code. */
s32 func_01EC4318(s32 *id_out, Type3 *settings) {
    Type2 options;
    Type1 any;
    s32 id = 0;
    s32 result;
    Type5 *session;
    Type4 *link;
    u32 i;
    Mode1 mode;

    if (settings->fC == 0) {
        return 2;
    }
    if (settings->f3C == 0) {
        return 2;
    }
    if (settings->f0 >= MODE_2) {
        return 2;
    }
    func_01EA8B78(&any);
    mode = settings->f0;
    *id_out = D_00169544 + 1;
    result = func_01EC4E30(&id, mode, settings->f24, settings->f28);
    if (result != 0) {
        return result;
    }
    *id_out = id;
    if (D_001681A0 != 0) {
        D_001681A0->f5C(id & 0x7FFFFFFF);
        D_001681A0->f14(id & 0x7FFFFFFF, 0);
        D_001681A0->f18(id & 0x7FFFFFFF, 0xFFFF, settings->f18);
    }
    session = func_01EC5248(id);
    session->f8 = 0;
    func_0011A370(&session->fC, settings, sizeof(session->fC));
    if (settings->f2C != 0 && settings->f30 != 0) {
        result = func_01EA9550(&session->fC.f2C, settings->f30);
        if (result != 0) {
            return result;
        }
        func_0011A370(session->fC.f2C, settings->f2C, settings->f30);
        session->fC.f30 = settings->f30;
    } else {
        session->fC.f2C = 0;
        session->fC.f30 = 0;
    }
    func_01EA8B78(&session->f80);
    set_callbacks(session, settings->f3C, settings->f44, settings->f40, settings->f50, settings->f48, settings->f4C,
                  settings->f38, settings->f54);
    for (i = 0; i < 2; i++) {
        link = session->f94[i];
        if (link != 0) {
            link->f90 = 0;
            link->f94 = 0;
            func_01EAB270(link->f20);
            func_01EAB270(link->f28);
            link->f30 = settings->f1C;
            link->f3C = 0;
            func_01EAB270(link->f34);
            link->f40 = settings->f20;
            link->f44 = 0;
            func_01EA6D50(link->f54);
            func_01EA6D50(link->f6C);
        }
    }
    session->f8 = 2;
    if (session->f4 == 1) {
        link = session->f94[1];
        if (link == 0) {
            return 3;
        }
        memset(&options, 0, sizeof(options));
        options.f0 = 1;
        options.f4 = 0x248;
        result = func_01EA75F8(&link->f1C, any, settings->f14, &options);
        if (result != 0) {
            return result;
        }
        link->f4 = 0;
    }
    if (session->f4 < 2) {
        link = session->f94[0];
        if (link == 0) {
            return 3;
        }
        link->f10 = settings->f4.f0;
        link->f14 = settings->f4.f4;
        link->f18 = settings->fC;
        memset(&options, 0, sizeof(options));
        options.f0 = 0;
        options.f8 = 1;
        result = func_01EA75F8(&link->f1C, settings->f4, settings->fC, &options);
        if (result != 0) {
            return result;
        }
        link->f4 = 1;
        session->f9C = link;
    }
    if (session->f9C == 0) {
        return 3;
    }
    if (session->f0 != session->f9C->f8) {
        return 0xCB20;
    }
    return func_01EC49F0(session);
}
