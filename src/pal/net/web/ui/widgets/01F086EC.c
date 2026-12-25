/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/pal/net.h"

typedef struct {
    char pad0[0xB8];
    char fB8[0x8B7C - 0xB8];
    s32 f8B7C;
    s32 f8B80;
} Type1;

extern s32 web_get_error(void);
extern void func_01F088BC(void *arg0, s32 arg1);
extern void func_01F087F8(s32 arg0, s32 arg1);
extern void func_01EEA8E8(void *o);
extern s32 func_01F09B50(Type1 *a0);
extern void net_download_poll_write(Type1 *a0);
extern void assert_fail(char *, s32);
extern char D_0019E4F0[];

/* Download manager step: runs the sync hook, flushes a pending request, dispatches on state f8B7C (1 restarts, 3 finishes when func_01F09B50 is done, others assert), then runs the sync hook again. */
void func_01F086EC__pal(Type1 *a0) {
    s32 state = a0->f8B7C;

    if (web_get_error()) {
        func_01F088BC(a0, -1);
    }
    if (a0->f8B80) {
        net_download_poll_write(a0);
    }
    switch (state) {
    case -1:
    case 0:
    case 2:
        break;
    case 1:
        func_01F087F8((s32)a0, 1);
        func_01EEA8E8(a0->fB8);
        break;
    case 3:
        if (func_01F09B50(a0)) {
            a0->f8B80 = 0;
            func_01F087F8((s32)a0, 0);
            func_01F088BC(a0, 0);
        }
        break;
    default:
        assert_fail(D_0019E4F0, 0xCA);
        break;
    }
    if (web_get_error()) {
        func_01F088BC(a0, -1);
    }
}
