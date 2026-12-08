/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "core_string.h"
#include "net_registry.h"

s32 func_01F0A2A0(const RegistryEntry *entry) {
    s32 i = 0;
loop:
    if (func_0011AB04(func_01F09C2C(entry))) {
        return 1;
    }
    entry++;
    i++;
    if (i < 5) goto loop;
    return 0;
}
