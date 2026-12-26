/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004BCDE0 (src/levels/39_multiplayer_menu/L39_004BCDE0.c, GPL-3.0), the same code in both games. */

typedef struct HashTable {
    u8 _00[0x88];
    long f88;
    long f90;
    u8 _98[8];
    s32 fA0;
} HashTable;
extern s32 **lh_find_slot(HashTable *, s32, s32 *);
/* Looks up `key` in the hash table and returns the stored data, or 0, counting hits and misses. */
s32 lh_retrieve(HashTable *table, s32 key) {
    s32 hash[4];
    s32 *node;
    table->fA0 = 0;
    node = *lh_find_slot(table, key, hash);
    if (node == 0) {
        table->f90++;
        return 0;
    }
    table->f88++;
    return *node;
}
