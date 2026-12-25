/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_allocator.h"
#include "network_diagnostic.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Obj Obj;
typedef struct Sub Sub;
typedef struct Conn Conn;
typedef struct Req Req;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Reply;

typedef struct {
    u8 pad0[0xC];
    void (*fC)(Conn *, s32, s32, s32, s32);
    void (*f10)(Conn *, s32, char *);
    u8 pad14[4];
    s32 (*f18)(Conn *, s32, Reply *);
} ConnVt;

struct Conn {
    ConnVt *vt;
};

typedef struct { char _p0[0x34]; void (*f34)(Sub *, s32); } SubVt;
struct Sub { char _p0[8]; SubVt *vt; };
typedef struct { char _p0[0xC]; void (*fC)(Obj *, Req *, Conn *, s32); } ObjVt;

struct Obj {
    ObjVt *vt;
    char _p4[4];
    char f8[0x10];
    s32 f18;
    s32 f1C;
    Sub *f20;
    char *f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    char f34[0x108];
    char f13C[0x404];
    char f540[0x118];
    char f658[0x40];
    char f698[0x8000];
    s32 f8698;
    s32 f869C;
    s32 f86A0;
    char _p86A4[8];
    char f86AC[0x408];
    s32 f8AB4;
    char _p8AB8[4];
    Conn *f8ABC;
    s32 f8AC0;
};

struct Req {
    char *f0;
    char *f4;
    char *f8;
    char *fC;
    char *f10;
    s32 f14;
    char *f18;
    s32 f1C;
};

extern char D_0016FCC0[];
extern char D_0019B870[];
extern char D_0019BA08[];
extern char D_0019BA10[];
extern char D_0019BA20[];
extern char D_0019BA28[];

extern void *libc_memcpy(void *, const void *, s32);
extern void *libc_memset(void *, s32, s32);
extern s32 libc_sprintf(s8 *, s8 *, ...);
extern char *libc_strstr(char *, char *);
extern void func_01EE9D70(Obj *);
extern void func_01EEAAA4(Obj *, s32, s32, s32);
extern s32 func_01EF072C(s32);
extern void func_01EF0B14(void *, s32);
extern void func_01EF221C(void *, s32);
extern void func_01F07060(Obj *, s32);
extern void func_01F070D0(Obj *);

/* Release the request buffers and optionally free the object. */
void func_01EE9E54(Obj *o, s32 flags) {
    o->vt = (ObjVt *)D_0016FCC0;
    if (o->f20 != 0) {
        assert_fail(D_0019B870, 0x58);
    }
    if (o->f8ABC != 0) {
        assert_fail(D_0019B870, 0x59);
    }
    func_01F070D0(o);
    func_01EF221C(o->f86AC, 2);
    func_01EF0B14(o->f540, 2);
    func_01EF221C(o->f13C, 2);
    func_01F07060(o, 0);
    if (flags & 1) {
        func_01EE9D70(o);
    }
}

/* Copy the response body into the connection reply and clear the consumed bytes. */
void func_01EEAD48(Obj *o, s32 arg1) {
    Reply reply;
    char *body;
    s32 len;
    s32 ok;

    if (o->f20 == 0) {
        assert_fail(D_0019B870, 0x2CC);
    }
    if (o->f8ABC == 0) {
        assert_fail(D_0019B870, 0x2D0);
        return;
    }
    o->f8ABC->vt->fC(o->f8ABC, o->f8AC0, arg1, o->f869C, o->f30);
    if (o->f869C == 0x12E) {
        return;
    }
    body = libc_strstr(o->f698, D_0019BA08);
    if (body == 0) {
        assert_fail(D_0019B870, 0x2DA);
    }
    body += 4;
    len = o->f28 - (body - o->f698);
    o->f8698 = 1;
    o->f2C = 0;
    ok = o->f8ABC->vt->f18(o->f8ABC, o->f8AC0, &reply);
    func_01EF072C(web_get_heap());
    if (ok != 0) {
        if (reply.f4 < len) {
            assert_fail(D_0019B870, 0x2EC);
        }
        libc_memcpy((void *)reply.f0, body, len);
        func_01EEAAA4(o, reply.f8, reply.f0, len);
    } else {
        assert_fail(D_0019B870, 0x2F4);
    }
    func_01EF072C(web_get_heap());
    libc_memset(body, 0, len);
    func_01EF072C(web_get_heap());
}

/* Reset the response state and send the request with any pending payload. */
void func_01EEAF24(Obj *o)
{
    char buf[0x110];
    Req req;

    if (o->f20 == NULL || o->f1C == 0 || o->f24 == NULL) {
        assert_fail(D_0019B870, 0x30C);
    }
    o->f18 = 0;
    o->f20->vt->f34(o->f20, 0);
    libc_memset(o->f698, 0, 0x8000);
    o->f28 = 0;
    o->f2C = 0;
    o->f869C = 0;
    o->f30 = 0;
    o->f86A0 = 0;
    libc_sprintf((s8 *)buf, (s8 *)D_0019BA10, o->f8, o->f658, o->f24, o->f34);
    req.f0 = o->f8;
    req.f4 = o->f658;
    req.f8 = o->f24;
    req.fC = o->f34;
    req.f14 = 0;
    req.f1C = 0;
    if (o->f8AB4 != 0) {
        req.f10 = o->f86AC;
        req.f18 = D_0019BA20;
        o->vt->fC(o, &req, o->f8ABC, o->f8AC0);
        o->f8AB4 = 0;
    } else {
        req.f10 = NULL;
        req.f18 = D_0019BA28;
        if (o->f8ABC == NULL) {
            assert_fail(D_0019B870, 0x341);
        } else {
            o->f8ABC->vt->f10(o->f8ABC, o->f8AC0, buf);
        }
        o->vt->fC(o, &req, o->f8ABC, o->f8AC0);
    }
}
