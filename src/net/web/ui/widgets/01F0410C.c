/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/net.h"

extern char D_0019E050[];

/* Returns the value of a string pair, or a default when it has none. */
char *func_01F0410C(const NetworkStringPair *entry) {
    if (entry->second == NULL) {
        assert_fail(D_0019E050, 0x24);
    }
    return entry->second;
}
