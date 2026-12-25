/* cflags: @ee29 -O2 -G0 */
#include "pal/l00_hash_table.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern void *obj_added_table[];
extern u64 func_L00_0051CA48(s32);
extern s32 obj_name_hash(s32 *, s32 *);
extern HashTable *func_L00_004F8D88(HashFunction, HashCompare);

/* Creates the hash table of added objects if it does not exist yet. Returns 0 only if creation
   fails. */
s32 init_added(void)
{
    HashTable *table;
    if (obj_added_table[0] != NULL) {
        return 1;
    }
    table = func_L00_004F8D88(func_L00_0051CA48, (HashCompare)obj_name_hash);
    obj_added_table[0] = table;
    return table != NULL;
}
