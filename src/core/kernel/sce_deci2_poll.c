/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 deci2_call(s32, void *);

/* Polls a DECI2 socket (kernel request 4). */
s32 sceDeci2Poll(s32 socket) {
    s32 tmp = socket;
    return deci2_call(4, &tmp);
}
