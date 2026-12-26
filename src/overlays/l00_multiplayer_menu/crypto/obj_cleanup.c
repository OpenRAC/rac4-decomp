/* cflags: @ee29 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct HashTable HashTable;
struct HashTable {
    char _p0[0x28];
    s64 f28;
};

s32 lh_free(void *);
s32 lh_doall(void *, void *);
extern HashTable *obj_added_table;
void obj_reset_added_references(void);
void obj_count_added_reference(void);
void obj_release_added_entry(void);

/* Counts the index references to each added object, frees each object once and destroys the
   table. */
void obj_cleanup(void) {
    if (obj_added_table != NULL) {
        obj_added_table->f28 = 0;
        lh_doall(obj_added_table, obj_reset_added_references);
        lh_doall(obj_added_table, obj_count_added_reference);
        lh_doall(obj_added_table, obj_release_added_entry);
        lh_free(obj_added_table);
        obj_added_table = NULL;
    }
}
