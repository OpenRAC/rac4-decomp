/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    char *scheme;
    u8 *host;
    u16 *port;
    char *path;
    s32 capacity;
} Parse;

typedef struct {
    char *scheme;
    char *host;
    s32 port;
    char *path;
    s32 first;
    s32 second;
    char *label;
    s32 zero;
} Request;

typedef struct Client Client;
typedef struct {
    u8 pad0[0x2C];
    void (*open)(Client *, char *);
} ClientOps;
struct Client {
    u8 pad0[0x10];
    ClientOps *ops;
};

typedef struct {
    u8 pad0[0x3A40];
    s32 f3A40;
    char scheme[0x10];
    u16 port;
    char host[0x82];
    u8 history[0x2038];
    s32 f5B10;
    u8 pad5B14[0xC];
    void *f5B20;
    u8 f5B24[0x83C];
    void (*f6360)(s32, s32, s32, s32, s32);
    void (*f6364)(s32, s32, s32, s32);
    void (*f6368)(s32, s32, s32, s32, s32);
    s32 f636C;
    s32 f6370;
    s32 f6374;
} Page;

extern char D_0019B460[];
extern char D_0019B500[];
extern char D_0019B508[];
extern char *libc_strstr(char *, char *) __attribute__((pure));
extern void *libc_memset(void *, s32, s32);
extern s32 libc_strlen(char *) __attribute__((pure));
extern char *libc_strncpy(char *, char *, s32);
extern void *web_copy_string(void *, const void *, s32);
extern s32 func_01EE8160(Page *, char *);
extern s32 func_01EE8090(Page *, char *);
extern Client *func_01EEE45C(void);
extern s32 func_01EE67DC(Page *, char *, char *);
extern void func_01F06D14(char *, Parse *);
extern char *func_01EF09DC(void *);
extern void func_01EF081C(void *, char *);
extern void *func_01F07100(void);
extern void *func_01F07458(void *, Request *, void *, Page *);
extern void func_01EE6F78(s32, s32, s32, s32, s32);
extern void func_01EE6EE0(s32, s32, s32, s32, s32);
extern void func_01EE7010(s32, s32, s32, s32);
extern void func_01EE955C(Page *, s32);
extern void assert_fail(const char *, s32);

/* Starts loading an address in a page: hands a script link to its client, else splits the address and queues the request. */
s32 func_01EE6B80(Page *page, char *source, s32 first, s32 second, s32 keep, char *label) {
    char path[0x101];
    char input[0x101];
    char base[0x101];
    Parse parsed;
    Parse relative;
    Request request;
    char *address;
    s32 size;
    char *current;
    char *sep;
    char *slash;
    char *name;
    char *rest;
    Client *client;

    if (source == NULL) {
        assert_fail(D_0019B460, 0x327);
    }
    web_copy_string(input, source, 0x101);
    if (func_01EE8160(page, source) != 0) {
        sep = libc_strstr(source, D_0019B500);
        rest = sep + 2;
        client = func_01EEE45C();
        client->ops->open(client, rest);
        return 1;
    }
    if (func_01EE8090(page, source) != 0) {
        address = source;
        {
            Parse *out = &parsed;
            u8 *host;

            out->scheme = page->scheme;
            host = (u8 *)page->host;
            out->port = &page->port;
            out->host = host;
            out->path = path;
            out->capacity = 0x101;
            func_01F06D14(address, out);
        }
    } else if (source[0] != '/') {
        size = 0x101;
        libc_memset(base, 0, 0x101);
        web_copy_string(base, func_01EF09DC(page->history), 0x101);
        if (func_01EE67DC(page, base, input) == 0) {
            assert_fail(D_0019B460, 0x34B);
            return 0;
        }
        address = base;
        {
            Parse *out = &relative;

            out->scheme = page->scheme;
            out->host = (u8 *)page->host;
            out->port = &page->port;
            out->path = path;
            out->capacity = size;
            func_01F06D14(address, out);
        }
    } else {
        libc_memset(path, 0, 0x101);
        name = func_01EF09DC(page->history);
        if (name != NULL) {
            current = name;
        } else {
            if (page->host != NULL) {
                current = page->host;
            } else {
                current = NULL;
            }
        }
        libc_strncpy(path, current, 0x101);
        slash = libc_strstr(path, D_0019B500);
        slash = libc_strstr(slash + 2, D_0019B508);
        if (slash == NULL) {
            assert_fail(D_0019B460, 0x372);
        }
        libc_strncpy(slash, input, libc_strlen(input) + 1);
        address = path;
        if (libc_strlen(path) >= 0x101U) {
            assert_fail(D_0019B460, 0x375);
        }
    }
    if (page->f5B10 != 0) {
        assert_fail(D_0019B460, 0x37E);
    }
    {
        request.scheme = page->scheme;
        request.host = page->host;
        request.port = page->port;
        request.first = first;
        request.second = second;
        request.label = label;
        request.path = path;
        request.zero = 0;
        if (page->f5B20 != 0) {
            assert_fail(D_0019B460, 0x38B);
        }
        page->f5B20 = func_01F07458(func_01F07100(), &request, page->f5B24, page);
        if (page->f5B20 == 0) {
            return 0;
        }
    }
    if (keep != 0) {
        func_01EF081C(page->history, address);
    }
    page->f6360 = func_01EE6F78;
    page->f6368 = func_01EE6EE0;
    page->f6364 = func_01EE7010;
    page->f636C = 0;
    page->f6370 = 0;
    page->f6374 = 0;
    page->f3A40 = 0;
    func_01EE955C(page, 1);
    return 1;
}
