/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/net.h"
/* Writes the id `id` at index `index` of the table `table` and counts it, when the table has room for
   entries. */
void net_id_table_store(s32 index, s32 id, s32 *table) {
    s32 count;

    if ((table != NULL) && (table[1] != 0)) {
        if (table[2] != 0) {
            count = table[0] + 1;
            *(s16 *)((index * 4) + table[2]) = id;
            table[0] = count;
        }
    }
}
