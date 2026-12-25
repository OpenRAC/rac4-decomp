/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 func_00126FD0(s32, void *);

/* Asks the debug link to send on a DECI2 socket to the given destination node (kernel request
   3). */
s32 sceDeci2ReqSend(s32 socket, s8 destination) {
    struct {
        s32 a;
        s32 b;
    } args;
    args.a = socket;
    args.b = destination;
    return func_00126FD0(3, &args);
}
