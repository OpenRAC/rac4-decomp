/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 net_unlock_mp(void);
s32 net_context_get_mp(s32);
extern s32 net_h_errno_fallback_word[];

/* Returns the address of the calling thread's resolver error word, or of a fallback word when no
   context can be made. */
void *net_h_errno_ptr_mp(void) {
    s32 temp_v0;

    temp_v0 = net_context_get_mp(1);
    if (temp_v0 == 0) {
        return net_h_errno_fallback_word;
    }
    net_unlock_mp();
    return (void *)(temp_v0 + 0x10);
}
