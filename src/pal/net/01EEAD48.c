/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Conn Conn;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Reply;
typedef struct {
    char _p0[0xC];
    void (*fC)(Conn *, s32, s32, s32, s32);
    char _p10[0x8];
    s32 (*f18)(Conn *, s32, Reply *);
} ConnVt;
struct Conn {
    ConnVt *vt;
};
typedef struct {
    char _p0[0x20];
    void *f20;
    char _p24[0x4];
    s32 f28;
    s32 f2C;
    s32 f30;
    char _p34[0x664];
    char f698[0x8000];
    s32 f8698;
    s32 f869C;
    char _p86A0[0x41C];
    Conn *f8ABC;
    s32 f8AC0;
} Type1;

extern void func_01F0C090(char *, s32);
extern char D_0019B8F0[];
extern char D_0019BA88[];
extern char *func_00122160(char *, char *);
extern s32 func_01EEE13C(void);
extern s32 func_01EF072C();
extern void func_0011A370(void *, void *, s32);
extern void func_0011A518(void *, s32, s32);
extern void func_01EEAAA4(Type1 *, s32, s32, s32);

/* Sends the request through the connection, then copies the body that follows the header end mark in the buffer into the reply buffer and clears it. */
void func_01EEAD48(Type1 *o, s32 arg1) {
    Reply reply;
    char *body;
    s32 len;
    s32 ok;

    if (o->f20 == 0) {
        func_01F0C090(D_0019B8F0, 0x2CC);
    }
    if (o->f8ABC == 0) {
        func_01F0C090(D_0019B8F0, 0x2D0);
        return;
    }
    o->f8ABC->vt->fC(o->f8ABC, o->f8AC0, arg1, o->f869C, o->f30);
    if (o->f869C == 0x12E) {
        return;
    }
    body = func_00122160(o->f698, D_0019BA88);
    if (body == 0) {
        func_01F0C090(D_0019B8F0, 0x2DA);
    }
    body += 4;
    len = o->f28 - (body - o->f698);
    o->f8698 = 1;
    o->f2C = 0;
    ok = o->f8ABC->vt->f18(o->f8ABC, o->f8AC0, &reply);
    func_01EF072C(func_01EEE13C());
    if (ok != 0) {
        if (reply.f4 < len) {
            func_01F0C090(D_0019B8F0, 0x2EC);
        }
        func_0011A370((void *)reply.f0, body, len);
        func_01EEAAA4(o, reply.f8, reply.f0, len);
    } else {
        func_01F0C090(D_0019B8F0, 0x2F4);
    }
    func_01EF072C(func_01EEE13C());
    func_0011A518(body, 0, len);
    func_01EF072C(func_01EEE13C());
}
