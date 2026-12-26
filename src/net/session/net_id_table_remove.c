/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u16 id; u16 f2; s32 f4; s32 f8; s32 fC; } Ent;
typedef struct { s32 f0; Ent e[16]; u32 count; } Tab;
extern Tab net_id_table;
extern void *libc_memset(void *, s32, u32);
/* Clears the table entry with this id and lowers the entry count. Returns 2 when the id is zero
   or not found. */
s32 net_id_table_remove(u16 id) {
    u32 i;
    if (id == 0) {
        return 2;
    }
    for (i = 0; i < 16; i++) {
        if (id == net_id_table.e[i].id) {
            libc_memset(&net_id_table.e[i], 0, sizeof(Ent));
            net_id_table.count--;
            return 0;
        }
    }
    return 2;
}
