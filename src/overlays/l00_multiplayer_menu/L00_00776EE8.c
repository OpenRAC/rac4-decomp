#include "common.h"

#include "pal/global_002234A4.h"
extern void *D_002233A4;

typedef struct {
    char text[0x148];
} Record;

typedef struct {
    u8 pending;
    u8 pad1[3];
    Record primary;
    u8 pad14C[0x1E8 - 0x14C];
    u32 ids[20];
    u8 waiting[20];
    Record *records[20];
} RecordTable;

typedef struct {
    u8 pad0[0x5C];
    RecordTable *table;
} MenuContext;

extern char D_00221870[];
extern s32 func_0011D9A8(const char *, const char *, ...);

void func_L00_00776EE8(const Record *record)
{
    RecordTable *table = ((MenuContext *)D_002233A4)->table;
    u32 id;
    s32 slot;
    s32 i;

    if (func_0011D9A8(record->text, D_00221870, &id) != 1) return;
    if (id == 0) {
        table->pending = 0;
        table->primary = *record;
    } else {
        slot = -1;
        for (i = 0; i < 20; i++) {
            if (id == table->ids[i]) slot = i;
        }
        if (slot != -1) {
            table->waiting[slot] = 0;
            if (table->records[slot]) {
                *table->records[slot] = *record;
            }
        }
    }
}
