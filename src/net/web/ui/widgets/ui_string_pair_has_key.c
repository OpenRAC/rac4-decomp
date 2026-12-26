/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "core_string.h"
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_svuristore_cpp[];

/* Returns whether the pair's key equals the given string; 0 for a null key. */
s32 ui_string_pair_has_key(const NetworkStringPair *entry, const char *key) {
    if (key == NULL) {
        assert_fail(str_svuristore_cpp, 0x31);
    }
    return libc_strcmp(key, entry->first) == 0;
}
