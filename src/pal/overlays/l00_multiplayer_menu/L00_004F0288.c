/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad00[0x204];
    char host[0x200];
    s32 mode;
    u16 port;
} MenuHostState;

extern char *func_0011AFC8(char *, const char *, u32);
extern s32 D_L00_004885AC[];
extern MenuHostState D_L00_004885B0[];
extern char D_L00_004887B4[];

s32 func_L00_004F0288(s32 mode, const char *name, u16 port)
{
    MenuHostState *state;
    s8 last;
    s32 result;

    if (name == NULL || port == 0) {
        return -11;
    }
    if (D_L00_004885AC[0] == 0) {
        return -8;
    }
    if (mode == 1) {
        char *host = D_L00_004887B4;
        func_0011AFC8(host, name, 0x200);
        state = (MenuHostState *)(host - 0x204);
        last = state->host[0x1FF];
        result = -5;
        state->port = port;
        if (last != 0) {
            return result;
        }
        state->mode = mode;
    } else {
        D_L00_004885B0->mode = 0;
    }
    return 0;
}
