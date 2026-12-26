#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *(*crypto_realloc_func[])(void *, u32, u32);
/* from rac3-decomp's func_001268A8 */
void *crypto_realloc(void *buffer, u32 new_size, u32 old_size)
{
    return crypto_realloc_func[0](buffer, new_size, old_size);
}
