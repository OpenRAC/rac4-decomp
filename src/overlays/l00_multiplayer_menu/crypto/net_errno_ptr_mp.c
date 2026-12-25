/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s32 net_unlock_mp();
s32 net_context_get_mp(s32);
extern s32 D_004A9BAC[];

/* Returns the address of the calling thread's network error word, or of a fallback word when no
   context can be made. */
void *net_errno_ptr_mp(void) {
    s32 temp_v0;

    temp_v0 = net_context_get_mp(1);
    if (temp_v0 == 0) {
        return D_004A9BAC;
    }
    net_unlock_mp();
    return temp_v0 + 0xC;
}
