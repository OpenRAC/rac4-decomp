/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -fno-optimize-sibling-calls -mno-split-addresses */
#include "network_allocator.h"
#include "core_string.h"
#include "network_diagnostic.h"
#include "network_string.h"

extern char D_0019E050[];

/* Allocate and copy the two strings owned by a registry entry. */
void func_01F041A0(NetworkStringPair *entry, char *key, char *value)
{
    s32 arena;

    if (entry->first != NULL || entry->second != NULL)
        func_01F0C090(D_0019E050, 0x38);

    arena = func_01EEE13C();
    entry->first = func_01EF04A4(arena, func_0011AB04(key) + 1, 0, 0x3A, D_0019E050);
    entry->second = func_01EF04A4(arena, func_0011AB04(value) + 1, 0, 0x3B, D_0019E050);

    if (key == NULL || value == NULL)
        func_01F0C090(D_0019E050, 0x3E);

    func_01EEDCD0(entry->first, key, func_0011AB04(key) + 1);
    func_01EEDCD0(entry->second, value, func_0011AB04(value) + 1);
}
