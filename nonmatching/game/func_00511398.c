/* Not matching yet: SIZE ours 180 / disc 176 (tools/try_func.py func_00511398 --diff). Not part of the build. */
#include "common.h"

typedef struct Record {
    u32 key;
    struct Record *next;
} Record;

extern s32 D_00220B88;
extern s32 D_00220B90;
extern s32 D_00220B8C;
extern s32 D_00220B94;
extern s32 D_003D37E0[];
extern u8 *D_00339270[];
extern Record *D_00339238[];

/* Returns the record of a handle: the pool slot at its index, else the type's live list; 0 if absent. */
Record *func_00511398(u32 key) {
    u32 type = (key & D_00220B90) >> D_00220B88;
    Record *record = (Record *)(D_00339270[type] + ((key & D_00220B94) >> D_00220B8C) * D_003D37E0[type]);

    if (record->key == key) {
        return record;
    }
    for (record = D_00339238[type]; record != 0; record = record->next) {
        if (record->key == key) {
            return record;
        }
    }
    return 0;
}
