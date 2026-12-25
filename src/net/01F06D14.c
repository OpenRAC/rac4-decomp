/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern char D_0019E360[];
extern char D_0019E378[];
extern char D_0019E380[];
extern char D_0019E388[];
extern char *func_00122160(char *, char *);
extern void func_01F0C090(char *, s32);
extern char *func_0011AFC8(char *, const char *, u32);
extern void *func_0011A518(void *, s32, u32);
extern u32 func_0011EB90(char *);
extern s32 func_0011AB04(char *);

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

    if (func_00122160(url, D_0019E378) == NULL) {
        func_01F0C090(D_0019E360, 0x100);
    }
    start = func_00122160(url, D_0019E378) + 2;
    slash = func_00122160(url, D_0019E380);
    schemeLength = slash - url;
    if (schemeLength >= 15) {
        func_01F0C090(D_0019E360, 0x105);
    }
    __builtin_memcpy(target->scheme, url, 15);
    target->scheme[schemeLength] = 0;
    colon = func_00122160(start, D_0019E380);
    path = func_00122160(start, D_0019E388);
    hostLength = colon - start;
    if (colon == NULL) {
        hostLength = path - start;
    }
    portLength = path - colon;
    func_0011AFC8(target->host, start, hostLength);
    target->host[hostLength] = 0;
    port = 0x50;
    if (colon != NULL) {
        start = start + hostLength + 1;
        if (portLength >= 7) {
            func_01F0C090(D_0019E360, 0x11E);
        }
        func_0011A518(digits, 0, 6);
        func_0011AFC8(digits, start, portLength);
        port = func_0011EB90(digits);
        if (port > 0xFFFF) {
            func_01F0C090(D_0019E360, 0x128);
            port = 0x50;
        }
    }
    *target->port = port;
    func_0011A518(target->path, 0, target->pathSize);
    func_0011AFC8(target->path, path, func_0011AB04(path) + 1);
}
