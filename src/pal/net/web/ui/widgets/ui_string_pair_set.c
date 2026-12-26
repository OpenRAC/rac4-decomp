/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -fno-optimize-sibling-calls -mno-split-addresses */
#include "network_allocator.h"
#include "core_string.h"
#include "network_diagnostic.h"
#include "network_string.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern char str_svuristore_cpp[];

/* Allocate and copy the two strings owned by a registry entry. */
void ui_string_pair_set(NetworkStringPair *entry, char *key, char *value)
{
    s32 arena;

    if (entry->first != NULL || entry->second != NULL)
        assert_fail(str_svuristore_cpp, 0x38);

    arena = web_get_heap();
    entry->first = heap_alloc(arena, libc_strlen(key) + 1, 0, 0x3A, str_svuristore_cpp);
    entry->second = heap_alloc(arena, libc_strlen(value) + 1, 0, 0x3B, str_svuristore_cpp);

    if (key == NULL || value == NULL)
        assert_fail(str_svuristore_cpp, 0x3E);

    web_copy_string(entry->first, key, libc_strlen(key) + 1);
    web_copy_string(entry->second, value, libc_strlen(value) + 1);
}
