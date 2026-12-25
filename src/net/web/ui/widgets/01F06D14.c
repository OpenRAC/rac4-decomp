/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern char D_0019E360[];
extern char D_0019E378[];
extern char D_0019E380[];
extern char D_0019E388[];
extern char *libc_strstr(char *, char *);
extern void assert_fail(char *, s32);
extern char *libc_strncpy(char *, const char *, u32);
extern void *libc_memset(void *, s32, u32);
extern u32 func_0011EB90(char *);
extern s32 libc_strlen(char *);

typedef struct {
    char c[15];
} Scheme;

typedef struct {
    char *scheme;
    char *host;
    u16 *port;
    char *path;
    u32 pathSize;
} Target;

/* Splits a url "scheme://host:port/path" into its scheme, host, port (80 by default) and path,
 * asserting on a malformed one. */
void func_01F06D14(char *url, Target *target) {
    char *start;
    char *slash;
    char *colon;
    char *path;
    s32 schemeLength;
    s32 hostLength;
    s32 portLength;
    u32 port;
    char digits[6];

    if (libc_strstr(url, D_0019E378) == NULL) {
        assert_fail(D_0019E360, 0x100);
    }
    start = libc_strstr(url, D_0019E378) + 2;
    slash = libc_strstr(url, D_0019E380);
    schemeLength = slash - url;
    if (schemeLength >= 15) {
        assert_fail(D_0019E360, 0x105);
    }
    __builtin_memcpy(target->scheme, url, 15);
    target->scheme[schemeLength] = 0;
    colon = libc_strstr(start, D_0019E380);
    path = libc_strstr(start, D_0019E388);
    hostLength = colon - start;
    if (colon == NULL) {
        hostLength = path - start;
    }
    portLength = path - colon;
    libc_strncpy(target->host, start, hostLength);
    target->host[hostLength] = 0;
    port = 0x50;
    if (colon != NULL) {
        start = start + hostLength + 1;
        if (portLength >= 7) {
            assert_fail(D_0019E360, 0x11E);
        }
        libc_memset(digits, 0, 6);
        libc_strncpy(digits, start, portLength);
        port = func_0011EB90(digits);
        if (port > 0xFFFF) {
            assert_fail(D_0019E360, 0x128);
            port = 0x50;
        }
    }
    *target->port = port;
    libc_memset(target->path, 0, target->pathSize);
    libc_strncpy(target->path, path, libc_strlen(path) + 1);
}
