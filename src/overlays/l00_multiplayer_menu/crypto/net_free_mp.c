/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void libc_free(void *);
extern s32 (*net_free_hook)(void *);

/* Frees a block through the hook in `net_free_hook`, or through `libc_free` when no hook is set. */
void net_free_mp(void *memory) {
    if (net_free_hook == NULL) {
        libc_free(memory);
        return;
    }
    net_free_hook(memory);
}
