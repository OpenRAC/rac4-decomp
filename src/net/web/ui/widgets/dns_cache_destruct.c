/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"

extern s32 D_001B7FE0[];

/* Walks the 8 entries of the table at D_001B7FE0 backwards without doing anything to them. */
void dns_cache_destruct(void) {
    void *var_v1;

    if (D_001B7FE0 != NULL) {
        var_v1 = D_001B7FE0 + 0x118;
        if (var_v1 != D_001B7FE0) {
            do {
                var_v1 -= 0x8C;
            } while (var_v1 != D_001B7FE0);
        }
    }
}
