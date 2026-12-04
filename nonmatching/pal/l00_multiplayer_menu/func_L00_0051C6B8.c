/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL SCES_532.85 near miss. BYTES 90/216.
 * The null checks, loop entry and return branches still differ.
 * The table initialization and lookup call the mapped C definitions.
 * The hash and comparison callbacks read the key's fields at +0 and +8.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0051C6B8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0051C6B8.c --diff.
 */
#include "pal/l00_hash_table.h"

typedef struct {
    u32 type;
    u8 pad04[4];
    void *key;
} PalMenuLookupKey;

typedef struct {
    u8 pad00[4];
    s32 indirect;
    u8 pad08[4];
    void *value;
} PalMenuLookupEntry;

extern HashTable *D_004A03AC;
extern s32 func_L00_0051C080(void);
extern s32 func_L00_004F8BE0(HashTable *table, s32 key);

void *func_L00_0051C6B8(void *value, u32 type)
{
    PalMenuLookupKey key;
    PalMenuLookupEntry *entry;
    s32 hops = 0;
    u32 indirect;

    if (value == NULL || (D_004A03AC == NULL && !func_L00_0051C080())) {
        return NULL;
    }
    indirect = type & 0x8000;
    key.key = value;
    type &= ~0x8000;
    key.type = type;
    for (;;) {
        entry = (PalMenuLookupEntry *)func_L00_004F8BE0(D_004A03AC, (s32)&key);
        if (entry == NULL) {
            return NULL;
        }
        if (entry->indirect == 0) {
            return entry->value;
        }
        if (indirect != 0) {
            return entry->value;
        }
        if (++hops >= 11) {
            return NULL;
        }
        key.key = entry->value;
    }
}
