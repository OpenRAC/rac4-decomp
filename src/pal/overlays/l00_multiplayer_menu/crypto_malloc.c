/* cflags: -O2 -G0 -Wuninitialized */
#include "pal/l00_hash_table.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
extern void *(*crypto_malloc_func_full)(s32 size);
void *crypto_malloc(s32 size)
{
    return crypto_malloc_func_full(size);
}

extern void *(*crypto_realloc_func_full)(void *, u32, u32);

void *crypto_realloc(void *buffer, u32 newSize, u32 oldSize)
{
    return crypto_realloc_func_full(buffer, newSize, oldSize);
}

extern void (*crypto_free_func)(void *memory);

void crypto_free(void *memory)
{
    crypto_free_func(memory);
}
