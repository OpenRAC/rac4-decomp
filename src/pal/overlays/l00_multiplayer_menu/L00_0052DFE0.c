/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "menu_entry_array.h"

typedef struct {
    MenuEntryArray *value;
    u32 f04;
} PalRegisteredEntries;

typedef struct {
    void *f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    MenuEntryArray *f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    PalRegisteredEntries entries;
} PalRegisteredRecord;

extern MenuEntryArray *D_004A1B00[];
extern u32 D_004A1B04[];
extern s32 func_L00_0051AF08(s32 index, MenuEntryArray **table, s64 key, s32 a, s32 b, s32 c, s32 d);
extern void *func_0011A518(void *, s32, u32);
extern void func_L00_0051B248(MenuEntryArray *table, void *record, MenuEntryArray **entries);
extern void func_L00_0051B170(MenuEntryArray *table, void *record, MenuEntryArray **entries);
extern void func_L00_00508810(MenuEntryArray *array, MenuEntryRelease release);
extern void func_L00_00530B18(void *entry);

s32 func_L00_0052DFE0(s64 key, s32 a, s32 b, s32 c, s32 d)
{
    s32 index = D_004A1B04[0];

    D_004A1B04[0] = (u32)index + 1;
    return func_L00_0051AF08(index, D_004A1B00, key, a, b, c, d);
}

void func_L00_0052E108(PalRegisteredRecord *record, void *first, s32 second, s32 third)
{
    record->f00 = first;
    record->f08 = second;
    record->f04 = 0;
    record->f14 = 0;
    record->f18 = 0;
    record->f1C = NULL;
    record->f20 = 0;
    record->f24 = 0;
    record->f28 = 0;
    record->f0C = third;
    record->f10 = 10;
    func_0011A518(&record->entries, 0, sizeof(record->entries));
    func_L00_0051B248(D_004A1B00[0], record, &record->entries.value);
}

void func_L00_0052E1C0(PalRegisteredRecord *record)
{
    if (record->f1C != NULL) {
        func_L00_00508810(record->f1C, func_L00_00530B18);
        record->f1C = NULL;
    }
    func_L00_0051B170(D_004A1B00[0], record, &record->entries.value);
    func_0011A518(&record->entries, 0, sizeof(record->entries));
}

void func_L00_0052E188(PalRegisteredRecord *record)
{
    if (record->f1C != NULL) {
        func_L00_0052E1C0(record);
    }
    func_L00_004FB228(record);
}

void func_L00_0052E228(PalRegisteredRecord *record, s32 value)
{
    record->f10 = value;
}

s32 func_L00_0052E230(const PalRegisteredRecord *record)
{
    return record->f24;
}

void func_L00_0052E238(PalRegisteredRecord *record, s32 value)
{
    record->f24 = value;
}

s32 func_L00_0052E240(const PalRegisteredRecord *record)
{
    return record->f20;
}

s32 func_L00_0052E248(const PalRegisteredRecord *record)
{
    return record->f28;
}
