/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_string.h"
#include "network_diagnostic.h"
#include "core_string.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char bytes[127]; } Pair;
typedef struct { Pair entries[16]; } Table;

extern char D_0019C500[];
extern void *libc_memset(void *, s32, u32);

/* Replace or remove a value, remembering the first available slot for insertion. */
s32 func_01EEFF4C(Table *table, char *key, char *value)
{
    u32 length;
    u32 i;
    char *freeSlot;
    if (table->entries[15].bytes[126])
        assert_fail(D_0019C500, 0x4C);
    length = libc_strlen(key);
    if (length + libc_strlen(value) + 2 >= 128) {
        assert_fail(D_0019C500, 0x55);
        return 0;
    }
    freeSlot = NULL;
    for (i = 0; i < 16; ++i) {
        char *slot = table->entries[i].bytes;
        if (slot[126])
            assert_fail(D_0019C500, 0x60);
        if (!slot[0] && !freeSlot) {
            freeSlot = slot;
        } else if (libc_strcmp(slot, key) == 0) {
            if (!value[0]) {
                libc_memset(slot, 0, 127);
            } else {
                char *text = slot + length + 1;
                u32 size = 126 - length;
                libc_memset(text, 0, size);
                web_copy_string(text, value, size);
            }
            return 1;
        }
    }
    if (freeSlot) {
        web_copy_string(freeSlot, key, 127);
        web_copy_string(freeSlot + length + 1, value, 126 - length);
        return 1;
    }
    assert_fail(D_0019C500, 0x88);
    return 0;
}
