/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing  */
#include "pal/l00_hash_table.h"
#include "menu_entry_array.h"

typedef struct {
    s32 length;
    const u8 *data;
} PalStreamSpan;
typedef struct {
    u8 pad00[8];
    s32 needsEncoding;
    PalStreamSpan *encoded;
} PalStreamRecord;

extern s32 func_L00_00536448(PalStreamRecord *);
extern void *func_0011A370(void *, const void *, u32);

s32 func_L00_005368C0__pal(PalStreamRecord *record, u8 **cursor)
{
    PalStreamSpan *encoded;
    s32 length;

    if (record == NULL) {
        return 0;
    }
    if (record->needsEncoding != 0) {
        length = func_L00_00536448(record);
        if (length < 0) {
            return length;
        }
    }
    encoded = record->encoded;
    length = encoded->length;
    if (cursor != NULL) {
        func_0011A370(*cursor, encoded->data, length);
        *cursor += length;
    }
    return length;
}

typedef struct {
    u8 pad00[4];
    MenuEntryArray *entries;
    u8 pad08[4];
    void *data;
} PalRecordEntryStorage;

extern void func_L00_00516F68(void *);
extern void func_L00_00508310(MenuEntryArray *, MenuEntryRelease);
extern void func_L00_00536A10(void *);

void func_L00_00536E58(PalRecordEntryStorage *storage)
{
    func_L00_00516F68(storage->data);
    func_L00_00508310(storage->entries, func_L00_00536A10);
    func_L00_004FB228(storage);
}
