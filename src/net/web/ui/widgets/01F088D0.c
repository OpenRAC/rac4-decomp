/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 size;
    s32 pad4;
    void *data;
    u8 padC[0xC];
} Pool;

typedef struct {
    u8 pad0[4];
    char host[0x20];
    char f24[0x10];
    char f34[0x80];
    u16 fB4;
    u8 pad_B6[2];
    u8 fB8[0x8B7C - 0xB8];
    s32 f8B7C;
    s32 f8B80;
    u8 pad8B84[0x8B90 - 0x8B84];
    Pool pools[2];
    u8 pad8BC0[4];
    u8 f8BC4[0x10];
    char f8BD4[0x101];
} Session;

typedef struct {
    char *f0;
    char *f4;
    u16 *f8;
    char *fC;
    s32 f10;
} Parts;

typedef struct {
    char *f0;
    char *f4;
    s32 f8;
    char *fC;
    s32 f10;
    s32 f14;
    char *f18;
    s32 f1C;
} Config;

extern char D_0019E470[];
extern char D_0019E4A8[];
extern char D_0019E4B0[];

extern void assert_fail(char *, s32);
extern void *web_copy_string(void *, const void *, s32);
extern void func_01EF0C54(void *);
extern void func_01EF0BA8(void *);
extern s32 libc_strlen(const char *);
extern s32 func_01F06F10(const char *);
extern void func_01F06D14(const char *, Parts *);
extern s32 web_get_heap(void);
extern void *func_01EF04A4(s32, s32, s32, s32, char *);
extern s32 func_01EEA104(void *, Config *, Session *, Session *);
extern void func_01F088BC(void *, s32);

/* Copies the part of url behind its last slash, at most 32 bytes, into host. */
static __inline__ void last_part(const char *url, char *host) {
    s32 length;
    s32 end;
    s32 i;

    length = libc_strlen(url);
    end = length;
    for (i = 0; i < length; i++) {
        const char *p = url + end;

        if (*p == '/' || end == 0) {
            web_copy_string(host, p + 1, 0x20);
            break;
        }
        end--;
    }
}

/* Opens the session on the address url and returns 1, or 0 when the address or the connection fails. */
s32 func_01F088D0(Session *session, const char *url, s32 arg2, s32 arg3, const char *agent) {
    char path[0x101];
    char copy[0x101];
    Parts parts;
    Config config;
    char host[0x20];
    s32 i;

    if (url == NULL) {
        assert_fail(D_0019E470, 0x146);
    }
    if (session->f8B80 != 0) {
        assert_fail(D_0019E470, 0x147);
    }
    web_copy_string(session->f8BD4, agent, 0x101);
    func_01EF0C54(session->f8BC4);
    func_01EF0BA8(session->f8BC4);
    web_copy_string(copy, url, libc_strlen(url) + 1);
    if (func_01F06F10(url)) {
        {
            Parts *out = &parts;

            out->f0 = session->f24;
            out->f4 = session->f34;
            out->f8 = &session->fB4;
            out->fC = path;
            out->f10 = 0x101;
            func_01F06D14(url, out);
        }
    } else {
        assert_fail(D_0019E470, 0x161);
        return 0;
    }
    if (session->f8B7C != 0) {
        assert_fail(D_0019E470, 0x16B);
    }
    for (i = 0; i < 2; i++) {
        if (session->pools[i].data != NULL) {
            assert_fail(D_0019E470, 0x170);
        }
        session->pools[i].data = func_01EF04A4(web_get_heap(), session->pools[i].size, 4, 0x171, D_0019E470);
        if (session->pools[i].data == NULL) {
            assert_fail(D_0019E470, 0x172);
        }
    }
    config.f0 = D_0019E4A8;
    config.f4 = session->f34;
    config.f8 = session->fB4;
    config.fC = path;
    config.f10 = arg2;
    config.f14 = arg3;
    config.f18 = D_0019E4B0;
    config.f1C = 0;
    if (func_01EEA104(session->fB8, &config, session, session) == 0) {
        assert_fail(D_0019E470, 0x185);
        return 0;
    }
    last_part(url, host);
    web_copy_string(session->host, host, 0x20);
    func_01F088BC(session, 1);
    session->f8B80 = 1;
    return 1;
}
