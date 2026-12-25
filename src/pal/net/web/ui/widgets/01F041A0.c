/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -fno-optimize-sibling-calls -mno-split-addresses */
#include "network_allocator.h"
#include "core_string.h"
#include "network_diagnostic.h"
#include "network_string.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

extern char D_0019E050[];

/* Allocate and copy the two strings owned by a registry entry. */
void func_01F041A0(NetworkStringPair *entry, char *key, char *value)
{
    s32 arena;

    if (entry->first != NULL || entry->second != NULL)
        assert_fail(D_0019E050, 0x38);

    arena = web_get_heap();
    entry->first = func_01EF04A4(arena, libc_strlen(key) + 1, 0, 0x3A, D_0019E050);
    entry->second = func_01EF04A4(arena, libc_strlen(value) + 1, 0, 0x3B, D_0019E050);

    if (key == NULL || value == NULL)
        assert_fail(D_0019E050, 0x3E);

    web_copy_string(entry->first, key, libc_strlen(key) + 1);
    web_copy_string(entry->second, value, libc_strlen(value) + 1);
}
