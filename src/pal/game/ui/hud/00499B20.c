#include "common.h"

typedef struct {
    s32 id;
    u8 f4;
    s32 priority;
} RankedEntry;

typedef struct {
    u8 f0;
    s32 count;
    s32 f8;
    RankedEntry fC[10];
    RankedEntry *f84[10];
    RankedEntry *fAC[10];
} RankedList;

extern RankedList D_002F3508;

/* Adds entry entry_index to the ranked list if absent, inserting it by priority with flagged entries
   first. A nonzero flag also marks it and rebuilds the list of marked entries. */
void func_00499B20(s32 entry_index, s32 flag) {
    RankedEntry *entry = &D_002F3508.fC[entry_index];
    RankedEntry *other;
    s32 i;
    s32 k;
    s32 j;

    if (entry->id < 0) {
        entry->id = entry_index;
        for (i = 0; i < D_002F3508.count; i++) {
            other = D_002F3508.f84[i];
            if ((other->f4 && flag && (entry->priority > other->priority || (entry->priority == other->priority && entry->id < other->id)))
                || (!other->f4 && !flag && (entry->priority > other->priority || (entry->priority == other->priority && entry->id < other->id)))
                || (!other->f4 && flag)) {
                break;
            }
        }
        for (k = D_002F3508.count; i < k; k--) {
            D_002F3508.f84[k] = D_002F3508.f84[k - 1];
        }
        D_002F3508.f84[i] = entry;
        D_002F3508.f0 = 1;
        D_002F3508.count++;
    }
    if (flag && !entry->f4) {
        entry->f4 = 1;
        D_002F3508.f8 = 0;
        for (j = 0; j < 10; j++) {
            other = &D_002F3508.fC[j];
            if (other->id >= 0 && other->f4) {
                D_002F3508.fAC[D_002F3508.f8++] = other;
            }
        }
        D_002F3508.f0 = 1;
    }
}
