/* cflags: @ee296 -O2 -G0 -falign-loops=1 -mno-split-addresses -fno-schedule-insns */
#include "net_registry.h"
#include "network_diagnostic.h"

extern char D_0019E5C0[];

const char *func_01F0A0AC__pal(const RegistryEntry *entry, const char *name)
{
    s32 i;
    s32 found;
    if (name == NULL) {
        func_01F0C090(D_0019E5C0, 0xAC);
    }
    i = 0;
    do {
        found = func_01F09CAC(entry, name);
        i++;
        if (found != 0) {
            return func_01F09C2C(entry);
        }
        entry++;
    } while (i < 5);
    return NULL;
}
