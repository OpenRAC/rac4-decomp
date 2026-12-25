/* Not matching yet: BYTES 291/864 (122 words differ) (tools/try_func.py func_01EE6B80 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    char *scheme;
    char *host;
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
    s32 f5B20;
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
extern char *func_00122160(char *, char *);
extern void *func_0011A518(void *, s32, s32);
extern s32 func_0011AB04(char *);
extern char *func_0011AFC8(char *, char *, s32);
extern void *func_01EEDCD0(void *, const void *, s32);
extern s32 func_01EE8160(Page *, char *);
extern s32 func_01EE8090(Page *, char *);
extern Client *func_01EEE45C(void);
extern s32 func_01EE67DC(Page *, char *, char *);
extern void func_01F06D14(char *, Parse *);
extern char *func_01EF09DC(void *);
extern void func_01EF081C(void *, char *);
extern void *func_01F07100(void);
extern s32 func_01F07458(void *, Request *, void *, Page *);
extern void func_01EE6F78(s32, s32, s32, s32, s32);
extern void func_01EE6EE0(s32, s32, s32, s32, s32);
extern void func_01EE7010(s32, s32, s32, s32);
extern void func_01EE955C(Page *, s32);
extern void func_01F0C090(const char *, s32);

static __inline__ void split_address(Page *page, char *address, char *path) {
    Parse parsed;

    parsed.scheme = page->scheme;
    parsed.host = page->host;
    parsed.port = &page->port;
    parsed.path = path;
    parsed.capacity = 0x101;
    func_01F06D14(address, &parsed);
}

/* Starts loading an address in a page: hands a script link to its client, else splits the address and queues the request. */
s32 func_01EE6B80(Page *page, char *source, s32 first, s32 second, s32 keep, char *label) {
    char path[0x101];
    char input[0x101];
    char base[0x101];
    char *current;
    char *sep;
    char *rest;
    Client *client;

    if (source == NULL) {
        func_01F0C090(D_0019B460, 0x327);
    }
    func_01EEDCD0(input, source, 0x101);
    if (func_01EE8160(page, source) != 0) {
        sep = func_00122160(source, D_0019B500);
        rest = sep + 2;
        client = func_01EEE45C();
        client->ops->open(client, rest);
        return 1;
    }
    if (func_01EE8090(page, source) != 0) {
        split_address(page, source, path);
    } else if (source[0] != '/') {
        func_0011A518(base, 0, 0x101);
        func_01EEDCD0(base, func_01EF09DC(page->history), 0x101);
        if (func_01EE67DC(page, base, input) == 0) {
            func_01F0C090(D_0019B460, 0x34B);
            return 0;
        }
        source = base;
        split_address(page, base, path);
    } else {
        func_0011A518(path, 0, 0x101);
        current = func_01EF09DC(page->history);
        if (current == NULL) {
            if (page->host != NULL) {
                current = page->host;
            } else {
                current = NULL;
            }
        }
        func_0011AFC8(path, current, 0x101);
        sep = func_00122160(path, D_0019B500);
        rest = func_00122160(sep + 2, D_0019B508);
        if (rest == NULL) {
            func_01F0C090(D_0019B460, 0x372);
        }
        func_0011AFC8(rest, input, func_0011AB04(input) + 1);
        source = path;
        if (func_0011AB04(path) >= 0x101U) {
            func_01F0C090(D_0019B460, 0x375);
        }
    }
    if (page->f5B10 != 0) {
        func_01F0C090(D_0019B460, 0x37E);
    }
    {
        Request request;

        request.scheme = page->scheme;
        request.host = page->host;
        request.port = page->port;
        request.first = first;
        request.second = second;
        request.label = label;
        request.path = path;
        request.zero = 0;
        if (page->f5B20 != 0) {
            func_01F0C090(D_0019B460, 0x38B);
        }
        page->f5B20 = func_01F07458(func_01F07100(), &request, page->f5B24, page);
        if (page->f5B20 == 0) {
            return 0;
        }
    }
    if (keep != 0) {
        func_01EF081C(page->history, source);
    }
    page->f6360 = func_01EE6F78;
    page->f6364 = func_01EE7010;
    page->f6368 = func_01EE6EE0;
    page->f636C = 0;
    page->f6370 = 0;
    page->f6374 = 0;
    page->f3A40 = 0;
    func_01EE955C(page, 1);
    return 1;
}
