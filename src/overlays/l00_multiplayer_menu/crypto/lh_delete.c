/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BCD28). */
typedef struct LHash {
    char pad0[12]; u32 div;
    char pad1[24]; unsigned long limit;
    unsigned long count;
    char pad2[64]; unsigned long taken;
    unsigned long misses;
    char pad3[24]; s32 xA0;
} LHash;
extern s32 *lh_find_slot(LHash *, s32, void *);
extern void crypto_free(void *);
extern void func_L00_004F8E50(LHash *);
extern long func_0012FEB0(long, long);

/* Removes the entry matching `key` from the hash table and returns its data, or 0 when absent;
   contracts the table when the load drops low. */
s32 lh_delete(LHash *table, s32 key)
{
    s32 hash[4];
    s32 *link;
    s32 *node;
    s32 data;
    table->xA0 = 0;
    link = lh_find_slot(table, key, hash);
    node = (s32 *)*link;
    if (node == 0) { table->misses++; return 0; }
    *link = node[1];
    data = node[0];
    crypto_free(node);
    table->taken++; table->count--;
    if (table->div > 16) { if (table->limit >= func_0012FEB0(table->count << 8, table->div)) { func_L00_004F8E50(table); } }
    return data;
}
