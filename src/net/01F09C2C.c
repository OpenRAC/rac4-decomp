/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "net_registry.h"
#include "network_diagnostic.h"

extern char D_0019E5C0[];

const char *func_01F09C2C(const RegistryEntry *entry)
{
    if (entry->value == NULL) {
        func_01F0C090(D_0019E5C0, 0x2A);
    }
    return entry->value;
}
