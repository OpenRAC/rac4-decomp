/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: SIZE ours 1188 / disc 864.
 *
 * Bounded draft. The callback borrowed-storage contracts and two provisional literal identities remain unresolved.
 *
 * Best bounded draft: p2.c, SIZE 1188/864. p1.c emitted 968 bytes but used the double slash as the recognizers' bound instead of the independently verified colon delimiter and did not bound relative ascents or the optional port component. Both use a copied, padded input for the recognizers, typed requests, and guarded path reconstruction. The size difference comes from the added checks and their scheduling, including before the first copy and before each parse or suffix replacement. The diagnostic can return, so the retail diagnostic-only paths do not establish the needed bounds. The code at 01F06D14 copies host and path spans into buffers of different capacities; the relative merge at 01EE67DC requires enough separators in the stored base.
 *
 * D_0019B460 is already mapped to PAL 0019B4E0 and used by adjacent C. PAL 0019B580 and 0019B588 are distinct double-slash and slash literals, and the draft's proposed names for those two are provisional. The recognizers' delimiter is the separate colon at 0019B710 (canonical D_0019B690). The callback reached from 01EEE45C and the registry callbacks reached through 01F07458 still require provider and no-retention evidence, particularly for the scratch path in the dispatch record. No byte match or relocation audit.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01EE6B80 nonmatching/pal/net/func_01EE6B80.c --diff
 */
#include "core_string.h"
#include "network_diagnostic.h"
#include "network_string.h"

typedef struct History {
    char entries[32][0x101];
    s32 count;
} History;
typedef void (*RequestNotice)(s32, s32, s32, s32, s32);
typedef void (*CompletionNotice)(s32, s32, s32, s32);
typedef struct {
    u8 pad0[0x3A40];
    s32 f3A40;
    char scheme[0x10];
    u16 port;
    char host[0x82];
    History history;
    u8 pad5AFC[0x14];
    s32 f5B10;
    u8 pad5B14[0xC];
    s32 f5B20;
    u8 f5B24[0x83C];
    RequestNotice f6360;
    CompletionNotice f6364;
    RequestNotice f6368;
    s32 f636C;
    s32 f6370;
    s32 f6374;
} Page;
typedef struct {
    char *scheme;
    char *host;
    u16 *port;
    char *path;
    u32 capacity;
} ParseRequest;
typedef struct {
    s32 scheme;
    char *host;
    u32 port;
    char *path;
    s32 zero;
    s32 first;
    s32 second;
    const char *label;
} DispatchRequest;
typedef struct RegistryClient RegistryClient;
typedef struct {
    u8 pad0[0x2C];
    void (*f2C)(RegistryClient *, char *);
} RegistryClientOps;
struct RegistryClient {
    u8 pad0[0x10];
    RegistryClientOps *ops;
};

extern char D_0019B460[];
extern char D_0019B500[];
extern char D_0019B508[];
extern char D_0019B690[];
extern char *func_00122160(char *, char *);
extern char *func_00122110(char *, s32);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01EE8160(s32, char *);
extern s32 func_01EE8090(s32, char *);
extern s32 func_01EEE45C(void);
extern s32 func_01EE67DC(Page *, char *, char *);
extern void func_01F06D14(char *, ParseRequest *);
extern char *func_01EF09DC(char *);
extern void func_01EF081C(History *, char *);
extern void *func_01F07100(void);
extern s32 func_01F07458(s32, s32 *, s32, s32);
extern void func_01EE6F78(s32, s32, s32, s32, s32);
extern void func_01EE6EE0(s32, s32, s32, s32, s32);
extern void func_01EE7010(s32, s32, s32, s32);
extern void func_01EE955C(s32, s32);

// Prepares the page address and opens a registry entry for the request.
s32 func_01EE6B80(Page *page, char *source, s32 first, s32 second,
                 s32 history, const char *label)
{
    char path[0x101];
    char input[0x101];
    char base[0x101];
    ParseRequest parse;
    DispatchRequest request;
    char *current;
    char *separator;
    char *suffix;
    char *colon;
    char *relative;
    char *last_slash;
    u32 parents;
    u32 slashes;
    RegistryClient *client;

    if (source == NULL) {
        func_01F0C090(D_0019B460, 0x327);
        return 0;
    }
    func_0011A518(input, 0, sizeof(input));
    func_01EEDCD0(input, source, sizeof(input));
    colon = func_00122160(input, D_0019B690);
    if (colon != NULL && colon - input < 15 && func_01EE8160((s32)page, input)) {
        separator = func_00122160(input, D_0019B500);
        if (separator == NULL) {
            return 0;
        }
        client = (RegistryClient *)func_01EEE45C();
        if (client == NULL) {
            return 0;
        }
        client->ops->f2C(client, separator + 2);
        return 1;
    }
    if (colon != NULL && colon - input < 15 && func_01EE8090((s32)page, input)) {
        current = input;
        goto parse_address;
    }
    if (page->history.count <= 0 || page->history.count > 32) {
        return 0;
    }
    current = func_01EF09DC((char *)&page->history);
    if (input[0] != '/') {
        func_0011A518(base, 0, sizeof(base));
        func_01EEDCD0(base, current, sizeof(base));
        parents = 0;
        relative = input;
        while (relative[0] == '.') {
            if (relative[1] == '/') {
                relative += 2;
            } else if (relative[1] == '.' && relative[2] == '/') {
                relative += 3;
                parents++;
            } else {
                break;
            }
        }
        slashes = 0;
        last_slash = base;
        while ((last_slash = func_00122160(last_slash, D_0019B508)) != NULL) {
            slashes++;
            last_slash++;
        }
        if (slashes <= parents || func_01EE67DC(page, base, input) == 0) {
            func_01F0C090(D_0019B460, 0x34B);
            return 0;
        }
        current = base;
parse_address:
        separator = func_00122160(current, D_0019B500);
        if (separator == NULL || separator - current >= 15) {
            return 0;
        }
        suffix = func_00122160(separator + 2, D_0019B508);
        if (suffix == NULL || suffix - (separator + 2) >= sizeof(page->host)) {
            return 0;
        }
        colon = func_00122160(separator + 2, D_0019B690);
        if (colon != NULL && (colon >= suffix || suffix - colon >= 7)) {
            return 0;
        }
        parse.scheme = page->scheme;
        parse.host = page->host;
        parse.port = &page->port;
        parse.path = path;
        parse.capacity = sizeof(path);
        func_01F06D14(current, &parse);
    } else {
        func_0011A518(path, 0, sizeof(path));
        func_01EEDCD0(path, current, sizeof(path));
        separator = func_00122160(path, D_0019B500);
        suffix = separator == NULL ? NULL : func_00122160(separator + 2, D_0019B508);
        if (suffix == NULL) {
            func_01F0C090(D_0019B460, 0x372);
            return 0;
        }
        if (func_0011AB04(input) >= sizeof(path) - (u32)(suffix - path)) {
            func_01F0C090(D_0019B460, 0x375);
            return 0;
        }
        func_01EEDCD0(suffix, input, sizeof(path) - (u32)(suffix - path));
        current = path;
    }
    if (page->f5B10 != 0) {
        func_01F0C090(D_0019B460, 0x37E);
    }
    request.scheme = (s32)page->scheme;
    request.host = page->host;
    request.port = page->port;
    request.path = path;
    request.zero = 0;
    request.first = first;
    request.second = second;
    request.label = label;
    if (page->f5B20 != 0) {
        func_01F0C090(D_0019B460, 0x38B);
    }
    page->f5B20 = func_01F07458((s32)func_01F07100(), &request.scheme, (s32)page->f5B24, (s32)page);
    if (page->f5B20 == 0) {
        return 0;
    }
    if (history != 0) {
        func_01EF081C(&page->history, current);
    }
    page->f6360 = func_01EE6F78;
    page->f6364 = func_01EE7010;
    page->f6368 = func_01EE6EE0;
    page->f636C = 0;
    page->f6370 = 0;
    page->f6374 = 0;
    page->f3A40 = 0;
    func_01EE955C((s32)page, 1);
    return 1;
}
