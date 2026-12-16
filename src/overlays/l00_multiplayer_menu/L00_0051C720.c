/* cflags: @ee29 -O2 -G0 */
#include "pal/l00_hash_table.h"

extern void *D_004A1888[];
extern u64 func_L00_0051C548(s32);
extern s32 func_L00_0051C640(s32 *, s32 *);
extern HashTable *func_L00_004F8888(HashFunction, HashCompare);

s32 func_L00_0051C720(void)
{
    HashTable *table;
    if (D_004A1888[0] != NULL) {
        return 1;
    }
    table = func_L00_004F8888(func_L00_0051C548, (HashCompare)func_L00_0051C640);
    D_004A1888[0] = table;
    return table != NULL;
}
