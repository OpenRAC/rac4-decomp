#include "common.h"

typedef struct {
    s32 pad0;
    s32 f4;
} Info;

typedef struct {
    u8 pad0[4];
    s32 size;
    u8 pad8[0xC];
    s32 bytes;
    u8 data[0x100];
    char name[0x40];
    u8 pad158[4];
    s32 f15C;
    Info *info;
    s32 f164;
} Entry;

typedef struct {
    s32 count;
    s32 limit;
    s32 f8;
    s32 total;
    Entry entries[25];
} Table;

extern char *func_0011AFC8(char *, const char *, u32);
extern void func_00453608(void *, s32, s32);
extern void func_00453718(void *, const void *, u32);

/* Adds an entry to the table: its numbers, its name, a copy of its data, and the largest and total sizes so far. */
void func_004605A8(Table *table, const char *name, s32 arg2, Info *info, s32 size, s32 bytes, const void *data, s32 arg7) {
    table->entries[table->count].f15C = arg2;
    table->entries[table->count].info = info;
    table->entries[table->count].size = size;
    table->entries[table->count].bytes = bytes;
    table->entries[table->count].f164 = arg7;
    if (name != 0) {
        func_0011AFC8(table->entries[table->count].name, name, 0x40);
    } else {
        func_00453608(table->entries[table->count].data, 0, 0x40);
    }
    if (data != 0) {
        func_00453718(table->entries[table->count].data, data, bytes);
    } else {
        func_00453608(table->entries[table->count].data, 0, 0x100);
    }
    table->limit = table->limit < table->entries[table->count].info->f4 ? table->entries[table->count].info->f4 : table->limit;
    table->total += table->entries[table->count].size;
    table->count++;
}
