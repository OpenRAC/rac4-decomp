/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_http_utils_cpp[];
extern char url_scheme_separator[];
extern char url_colon_separator[];
extern char url_path_slash[];
extern char *libc_strstr(char *, char *);
extern void assert_fail(char *, s32);
extern char *libc_strncpy(char *, const char *, u32);
extern void *libc_memset(void *, s32, u32);
extern u32 libc_atoi(char *);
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
void url_parse_address(char *url, Target *target) {
    char *start;
    char *slash;
    char *colon;
    char *path;
    s32 schemeLength;
    s32 hostLength;
    s32 portLength;
    u32 port;
    char digits[6];

    if (libc_strstr(url, url_scheme_separator) == NULL) {
        assert_fail(str_http_utils_cpp, 0x100);
    }
    start = libc_strstr(url, url_scheme_separator) + 2;
    slash = libc_strstr(url, url_colon_separator);
    schemeLength = slash - url;
    if (schemeLength >= 15) {
        assert_fail(str_http_utils_cpp, 0x105);
    }
    __builtin_memcpy(target->scheme, url, 15);
    target->scheme[schemeLength] = 0;
    colon = libc_strstr(start, url_colon_separator);
    path = libc_strstr(start, url_path_slash);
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
            assert_fail(str_http_utils_cpp, 0x11E);
        }
        libc_memset(digits, 0, 6);
        libc_strncpy(digits, start, portLength);
        port = libc_atoi(digits);
        if (port > 0xFFFF) {
            assert_fail(str_http_utils_cpp, 0x128);
            port = 0x50;
        }
    }
    *target->port = port;
    libc_memset(target->path, 0, target->pathSize);
    libc_strncpy(target->path, path, libc_strlen(path) + 1);
}
