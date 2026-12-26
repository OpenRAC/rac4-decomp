/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct NetContext NetContext;
struct NetContext {
    char _p0[0xC];
    s32 error;
};

s32 *libc_errno_ptr();
s32 net_unlock_mp();
extern s32 net_set_global_errno;

/* Stores the error code in the context (and in the global errno when enabled), releases the
   network lock and returns 0 for no error, else -1. */
s32 net_return_mp(NetContext *context, s32 error) {
    context->error = error;
    if (net_set_global_errno != 0) {
        *libc_errno_ptr() = error;
    }
    net_unlock_mp();
    return (error == 0) ? 0 : -1;
}
