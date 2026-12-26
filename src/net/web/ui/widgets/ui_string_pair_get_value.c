/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_svuristore_cpp[];

/* Returns the value of a string pair, or a default when it has none. */
char *ui_string_pair_get_value(const NetworkStringPair *entry) {
    if (entry->second == NULL) {
        assert_fail(str_svuristore_cpp, 0x24);
    }
    return entry->second;
}
