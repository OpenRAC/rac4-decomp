#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct {
    s32 pad0;
    s32 f4;
} IopModuleInfo;

typedef struct {
    u8 pad0[4];
    s32 size;
    u8 pad8[0xC];
    s32 bytes;
    u8 data[0x100];
    char name[0x40];
    u8 pad158[4];
    s32 f15C;
    IopModuleInfo *info;
    s32 f164;
} IopModuleEntry;

typedef struct {
    s32 count;
    s32 limit;
    s32 f8;
    s32 total;
    IopModuleEntry entries[25];
} IopModuleList;

extern char *libc_strncpy(char *, const char *, u32);
extern void fill_words(void *, s32, s32);
extern void copy_aligned(void *, const void *, u32);

/* Adds an entry to the table: its numbers, its name, a copy of its data, and the largest and total sizes so far. */
void iop_module_list_add(IopModuleList *table, const char *name, s32 arg2, IopModuleInfo *info, s32 size, s32 bytes, const void *data, s32 arg7) {
    table->entries[table->count].f15C = arg2;
    table->entries[table->count].info = info;
    table->entries[table->count].size = size;
    table->entries[table->count].bytes = bytes;
    table->entries[table->count].f164 = arg7;
    if (name != 0) {
        libc_strncpy(table->entries[table->count].name, name, 0x40);
    } else {
        fill_words(table->entries[table->count].data, 0, 0x40);
    }
    if (data != 0) {
        copy_aligned(table->entries[table->count].data, data, bytes);
    } else {
        fill_words(table->entries[table->count].data, 0, 0x100);
    }
    table->limit = table->limit < table->entries[table->count].info->f4 ? table->entries[table->count].info->f4 : table->limit;
    table->total += table->entries[table->count].size;
    table->count++;
}
