/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 libc_free(s32);
extern s32 (*dme_release_hook)(s32);

/* Frees the block that pointer refers to through the installed hook or the runtime heap and
   clears the pointer. Returns 0. */
s32 dme_heap_free(s32 *pointer) {
    s32 block;

    block = *pointer;
    if (block != 0) {
        if (dme_release_hook == NULL) {
            libc_free(block);
        } else {
            dme_release_hook(block);
        }
        *pointer = 0;
    }
    return 0;
}
