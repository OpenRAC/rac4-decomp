/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 D_00167F5C;
extern s32 D_00167F60;

/* Stores the status callback and its user value. Returns 0. */
s32 dme_set_status_callback(s32 callback, s32 user) {
    D_00167F5C = callback;
    D_00167F60 = user;
    return 0;
}
