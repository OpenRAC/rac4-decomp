/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 libc_free();
extern s32 (*net_free_hook)();

/* Frees a block through the hook in `net_free_hook`, or through `libc_free` when no hook is set;
   the pointer is passed through in the argument register. */
void net_free_mp(void) {
    if (net_free_hook == NULL) {
        libc_free();
        return;
    }
    net_free_hook();
}
