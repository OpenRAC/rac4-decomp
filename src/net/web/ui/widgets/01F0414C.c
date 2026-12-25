/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "core_string.h"
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/core.h"
#include "names/net.h"

extern char D_0019E050[];

/* Returns whether the pair's key equals the given string; 0 for a null key. */
s32 func_01F0414C(const NetworkStringPair *entry, const char *key) {
    if (key == NULL) {
        assert_fail(D_0019E050, 0x31);
    }
    return libc_strcmp(key, entry->first) == 0;
}
