/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x204];
    char host[0x200];
    s32 mode;
    u16 port;
} MenuHostState;

extern char *libc_strncpy(char *, const char *, u32);
extern s32 D_L00_004885AC[];
extern MenuHostState D_L00_004885B0[];
extern char D_L00_004887B4[];

/* Sets the HTTP proxy host and port when `mode` is 1, otherwise turns the proxy off. Returns -11
   for a missing name or port, -8 when DNAS is not initialized and -5 when the host is too long. */
s32 dnas_proxy(s32 mode, const char *name, u16 port)
{
    MenuHostState *proxy;
    s8 terminator;
    s32 result;

    if (name == NULL || port == 0) {
        return -11;
    }
    if (D_L00_004885AC[0] == 0) {
        return -8;
    }
    if (mode == 1) {
        char *host = D_L00_004887B4;
        libc_strncpy(host, name, 0x200);
        proxy = (MenuHostState *)(host - 0x204);
        terminator = proxy->host[0x1FF];
        result = -5;
        proxy->port = port;
        if (terminator != 0) {
            return result;
        }
        proxy->mode = mode;
    } else {
        D_L00_004885B0->mode = 0;
    }
    return 0;
}
