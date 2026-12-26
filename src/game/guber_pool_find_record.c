#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Record {
    u32 key;
    struct Record *next;
} Record;

extern s32 object_id_type_shift;
extern s32 object_id_type_mask;
extern s32 object_id_index_shift;
extern s32 object_id_index_mask;
extern s32 guber_pool_record_sizes[];
extern u8 *guber_type_object_bases[];
extern Record *guber_record_lists[];

/* Returns the record of a handle: the pool slot at its index, else the type's live list; 0 if absent. */
Record *guber_pool_find_record(u32 key) {
    u32 type = (key & object_id_type_mask) >> object_id_type_shift;
    Record *record = (Record *)(guber_type_object_bases[type] + ((key & object_id_index_mask) >> object_id_index_shift) * guber_pool_record_sizes[type]);

    if (record->key == key) {
        return record;
    }
    for (record = guber_record_lists[type]; record != 0; record = record->next) {
        if (record->key == key) {
            return record;
        }
    }
    return 0;
}
