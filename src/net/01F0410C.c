/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "network_string.h"
#include "network_diagnostic.h"

extern char D_0019E050[];

char *func_01F0410C(const NetworkStringPair *entry) {
    if (entry->second == NULL) {
        func_01F0C090(D_0019E050, 0x24);
    }
    return entry->second;
}
