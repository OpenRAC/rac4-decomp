/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s32 net_unlock_mp(void);
s32 net_context_get_mp(s32);
extern s32 D_004A9BB0[];

/* Returns the address of the calling thread's resolver error word, or of a fallback word when no
   context can be made. */
void *net_h_errno_ptr_mp(void) {
    s32 temp_v0;

    temp_v0 = net_context_get_mp(1);
    if (temp_v0 == 0) {
        return D_004A9BB0;
    }
    net_unlock_mp();
    return (void *)(temp_v0 + 0x10);
}
