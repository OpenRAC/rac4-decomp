/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct AllocRecordSlot {
    u8 pad[0x34];
} AllocRecordSlot;

typedef struct AllocRecordTable {
    s32 f0;
    AllocRecordSlot records[0x280];
    u8 pad8204[0x8200];
    s32 record_count;
} AllocRecordTable;

extern s32 alloc_record_init(void *, s32, s32, void *);
extern s32 str_unused[];

/* Initializes all 640 records of an allocation-record table with the default name and resets its
   counter. */
void alloc_record_table_init(AllocRecordTable *table) {
    AllocRecordSlot *record;
    s32 i;

    record = table->records;
    table->record_count = 0;
    for (i = 0x27F; i >= 0; i--) {
        alloc_record_init(record, 0, 0, str_unused);
        record++;
    }
}
