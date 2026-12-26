/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u16 id; u16 f2; s32 f4; s32 f8; s32 fC; } Ent;
typedef struct { s32 f0; Ent e[16]; u32 count; } Tab;
extern Tab net_id_table;
/* Finds the table entry with this id. Without a match it returns the first entry whose id is not
   zero (an occupied one, though the code treats it as free), or null when all are zero. */
s32 net_id_table_find(u16 id, Ent **out) {
    u32 i;
    u32 free = 16;
    if (out == 0) {
        return 2;
    }
    *out = 0;

    for (i = 0; i < 16; i++) {
        if (id != 0 && id == net_id_table.e[i].id) {
            *out = &net_id_table.e[i];
            return 0;
        }
        if (net_id_table.e[i].id != 0 && free == 16) {
            free = i;
        }
    }
    if (*out == 0 && free != 16) {
        *out = &net_id_table.e[free];
    }
    return 0;
}
