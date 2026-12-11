/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "core_string.h"
#include "network_string.h"
#include "network_diagnostic.h"

extern char D_0019E050[];

s32 func_01F0414C(const NetworkStringPair *entry, const char *key) {
    if (key == NULL) {
        func_01F0C090(D_0019E050, 0x31);
    }
    return func_0011A8A0(key, entry->first) == 0;
}
