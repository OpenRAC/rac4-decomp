/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Socket Socket;

typedef struct {
    u8 pad0[0x20];
    void (*f20)(Socket *, s32, char *, s32);
} SocketVt;

struct Socket {
    u8 pad0[8];
    SocketVt *vt;
};

typedef struct {
    u8 pad0[0x1C];
    s32 address;
    Socket *socket;
    u8 pad24[0x138 - 0x24];
    s32 f138;
    char body[1];
} Request;

typedef struct {
    s32 f0;
    char f4[0x44];
    s32 f48;
} Account;

typedef struct {
    u8 pad0[0x2C];
    Account account;
} Session;

typedef struct {
    char *user, *name, *key, *extra;
} Fields;

extern char D_0019B870[];
extern char D_0019B888[];
extern char D_0019B8B8[];
extern char D_0019B8D0[];
extern char D_0019B918[];
extern char D_0019B930[];
extern char D_0019B948[];
extern char D_0019B960[];
extern char D_0019B978[];
extern char D_0019B988[];
extern char D_0019B9F0[];
extern void libc_memset(void *, s32, s32);
extern char *func_0011A700(char *, s32);
extern s32 libc_strlen(const char *) __attribute__((pure));
extern void func_01EEA678(Request *, char *, char *, char *, char *);
extern void func_01EEA774(Request *, char *, char *, char *, char *);
extern s32 web_copy_string(char *, char *, s32);
extern s32 func_01EEDE74(char *, s32, char *, ...);
extern Session *func_01EEE12C(void);
extern void func_01EEEDA0(Session *, char **, char **, char **, char **);
extern void *func_01EEFEB8(s32);
extern s32 func_01EF00F8(void *, char *, s32);
extern s32 func_01EF2244(void *, char *, s32);
extern s32 func_01EF2618(void *);
extern void assert_fail(char *, s32);

/* Writes the whole request with its header lines, digest and body text, and returns its length. */
s32 func_01EEA354(Request *request, char *method, char *out, s32 kind, s32 size, char *path) {
    char host[0x80];
    char body[0x1800];
    char digest[0x30];
    Fields fields;
    Session *session;
    Account *account;
    char *p;
    s32 has_body;

    if (out == NULL || method == NULL) {
        assert_fail(D_0019B870, 0x11C);
    }
    request->socket->vt->f20(request->socket, request->address, host, 0x80);
    p = out + func_01EEDE74(out, size, D_0019B888, path, method, host);
    if (func_01EF00F8(func_01EEFEB8(request->f138), p, 0x1C00 - (p - out)) == 0) {
        assert_fail(D_0019B870, 0x128);
    }
    libc_memset(body, 0, 0x1800);
    has_body = func_01EF2618(request->body);
    if (has_body != 0) {
        if (func_01EF2244(request->body, body, 0x1800) == 0) {
            assert_fail(D_0019B870, 0x131);
        }
    }
    if (kind == 1) {
        fields.user = NULL;
        fields.name = NULL;
        fields.key = NULL;
        fields.extra = NULL;
        func_01EEEDA0(func_01EEE12C(), &fields.user, &fields.name, &fields.extra, &fields.key);
        func_01EEA774(request, fields.user, fields.name, fields.key, digest);
    } else {
        func_01EEA678(request, method, p, body, digest);
    }
    p = func_0011A700(p, 0);
    if (p == NULL) {
        assert_fail(D_0019B870, 0x14E);
    }
    p += func_01EEDE74(p, 0x1C00 - (p - out), D_0019B8B8, D_0019B8D0);
    session = func_01EEE12C();
    account = &session->account;
    p += func_01EEDE74(p, 0x1C00 - (p - out), D_0019B918, account->f0);
    p += func_01EEDE74(p, 0x1C00 - (p - out), D_0019B930, account->f4);
    p += func_01EEDE74(p, 0x1C00 - (p - out), D_0019B948, account->f48);
    if (kind == 1) {
        p += func_01EEDE74(p, 0x1C00 - (p - out), D_0019B960, digest);
    } else {
        p += func_01EEDE74(p, 0x1C00 - (p - out), D_0019B978, digest);
    }
    if (has_body != 0 && body[0] != 0) {
        p += func_01EEDE74(p, 0x1C00 - (p - out), D_0019B988, libc_strlen(body), body);
    }
    web_copy_string(p, D_0019B9F0, 0x1C00 - (p - out));
    p += 2;
    return p - out;
}
