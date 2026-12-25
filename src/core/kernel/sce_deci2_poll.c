/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 func_00126FD0(s32, void *);

/* Polls a DECI2 socket (kernel request 4). */
s32 sceDeci2Poll(s32 socket) {
    s32 tmp = socket;
    return func_00126FD0(4, &tmp);
}
