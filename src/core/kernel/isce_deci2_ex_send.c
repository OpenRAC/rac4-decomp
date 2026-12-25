/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 func_00126FD0(s32, void *);

typedef struct { s32 a; s32 b; u32 c; } Args;

/* Sends up to c bytes from a buffer on a DECI2 socket from interrupt context (kernel request
   -6). */
s32 isceDeci2ExSend(s32 socket, s32 buffer, u16 length) {
    Args t;
    t.a = socket;
    t.b = buffer;
    t.c = length;
    return func_00126FD0(-6, &t);
}
