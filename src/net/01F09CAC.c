/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "core_string.h"
#include "net_registry.h"
#include "network_diagnostic.h"

extern char D_0019E5C0[];

s32 func_01F09CAC(const RegistryEntry *entry, const char *name)
{
    if (name == NULL) {
        func_01F0C090(D_0019E5C0, 0x36);
    }
    return func_0011A8A0(name, entry->name) == 0;
}
