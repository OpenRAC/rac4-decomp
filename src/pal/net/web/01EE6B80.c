/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct Page Page;
typedef struct Provider Provider;

typedef struct {
    u8 pad00[0x2C];
    void (*open)(Provider *, char *);
} ProviderMethods;

struct Provider {
    u8 pad00[0x10];
    ProviderMethods *methods;
};

typedef struct {
    char *scheme;
    char *host;
    u16 *port;
    char *path;
    s32 capacity;
} AddressParts;

typedef struct {
    char *scheme;
    char *host;
    s32 port;
    char *path;
    void *fields;
    s32 option;
    const char *label;
    s32 f1C;
} Request;

struct Page {
    u8 pad0000[0x3A40];
    s32 f3A40;
    char scheme[0x10];
    u16 port;
    char host[0x3AD8 - 0x3A56];
    u8 history[0x5B10 - 0x3AD8];
    s32 f5B10;
    u8 pad5B14[0x5B20 - 0x5B14];
    void *transport;
    u8 arena[0x6360 - 0x5B24];
    void (*f6360)(void);
    void (*f6364)(void);
    void (*f6368)(void);
    s32 f636C;
    s32 f6370;
    s32 f6374;
};

extern const char D_0019B460[], D_0019B500[], D_0019B508[];

extern s32 libc_strlen(const char *);
extern char *libc_strncpy(char *, const char *, u32);
extern void *libc_memset(void *, s32, u32);
extern char *libc_strstr(const char *, const char *) __attribute__((pure));
extern s32 func_01EE67DC(Page *, char *, char *);
extern s32 func_01EE8090(Page *, char *);
extern s32 func_01EE8160(Page *, char *);
extern void func_01EE955C(Page *, s32);
extern void web_copy_string(char *, const char *, s32);
extern Provider *func_01EEE45C(void);
extern void func_01EF081C(void *, char *);
extern char *func_01EF09DC(void *);
extern void func_01F06D14(char *, AddressParts *);
extern void *func_01F07100(void);
extern void *func_01F07458(void *, Request *, void *, Page *);
extern void assert_fail(const char *, s32);
extern void func_01EE6EE0(void), func_01EE6F78(void), func_01EE7010(void);

static __inline__ char *current_address(Page *page)
{
    char *current = func_01EF09DC(page->history);

    if (current)
        return current;
    return page->host ? page->host : NULL;
}

/* Open an address in a page: hand special schemes to their provider, make others absolute and send the request. */
s32 func_01EE6B80__pal(Page *page, char *address, void *fields, s32 option, s32 keep, const char *label)
{
    char path[0x101];
    char full[0x101];
    char base[0x101];
    char *slash;
    const char *current;
    char *opened;

    if (address == NULL)
        assert_fail(D_0019B460, 0x327);
    web_copy_string(full, address, sizeof(full));
    if (func_01EE8160(page, address)) {
        Provider *provider;
        char *target = libc_strstr(address, D_0019B500) + 2;

        provider = func_01EEE45C();
        provider->methods->open(provider, target);
        return 1;
    }
    if (func_01EE8090(page, address)) {
        AddressParts parts;
        AddressParts *split = &parts;

        split->scheme = page->scheme;
        split->host = page->host;
        split->port = &page->port;
        split->path = path;
        split->capacity = sizeof(path);
        func_01F06D14(address, split);
        opened = address;
    } else if (address[0] != '/') {
        s32 capacity = sizeof(path);

        libc_memset(base, 0, sizeof(base));
        web_copy_string(base, func_01EF09DC(page->history), sizeof(base));
        if (!func_01EE67DC(page, base, full)) {
            assert_fail(D_0019B460, 0x34B);
            return 0;
        }
        {
            AddressParts parts;
            AddressParts *split = &parts;

            split->scheme = page->scheme;
            split->host = page->host;
            split->port = &page->port;
            split->path = path;
            split->capacity = capacity;
            func_01F06D14(base, split);
            opened = base;
        }
    } else {
        libc_memset(path, 0, sizeof(path));
        current = current_address(page);
        libc_strncpy(path, current, sizeof(path));
        slash = libc_strstr(libc_strstr(path, D_0019B500) + 2, D_0019B508);
        if (slash == NULL)
            assert_fail(D_0019B460, 0x372);
        libc_strncpy(slash, full, libc_strlen(full) + 1);
        opened = path;
        if ((u32)libc_strlen(path) > 0x100)
            assert_fail(D_0019B460, 0x375);
    }
    if (page->f5B10 != 0)
        assert_fail(D_0019B460, 0x37E);
    {
        Request request;

        request.scheme = page->scheme;
        request.host = page->host;
        request.port = page->port;
        request.path = path;
        request.fields = fields;
        request.option = option;
        request.label = label;
        request.f1C = 0;
        if (page->transport != NULL)
            assert_fail(D_0019B460, 0x38B);
        page->transport = func_01F07458(func_01F07100(), &request, page->arena, page);
    }
    if (page->transport == NULL)
        return 0;
    if (keep)
        func_01EF081C(page->history, opened);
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
