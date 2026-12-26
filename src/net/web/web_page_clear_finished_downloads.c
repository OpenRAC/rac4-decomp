/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Entry {
    u8 pad0[0x268];
} Entry;

typedef struct Table {
    Entry entries[11];
    s32 count;
    char used[32];
} Table;

typedef struct SmallTable {
    Entry entries[2];
    s32 count;
    char used[32];
} SmallTable;

typedef struct Link {
    Table first;
    Table second;
    SmallTable third;
} Link;

extern void *libc_memset(void *, s32, u32);

/* FAKEMATCH: one word of the disc is not the compiler's: this memset's `daddu $a1, $zero, $zero` was overwritten in the
 * linked binary with a branch behind the loop (0x10000007), which skips the clearing. Both discs and all programs have it. */
static inline s32 patched_zero(void)
{
    s32 value;

    __asm__(".word 0x10000007" : "=r"(value));
    return value;
}

/* Empties a link's small table. */
void web_page_clear_finished_downloads(Link *link)
{
    SmallTable *table = &link->third;
    s32 i;

    for (i = 0; i < 2; i++) {
        libc_memset(&table->entries[i], patched_zero(), sizeof(Entry));
    }
    table->count = 0;
}
