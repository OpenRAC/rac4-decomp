#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *(*crypto_realloc_func[])(void);
/* from rac3-decomp's func_001268A8 */
void *crypto_realloc(void)
{
    return crypto_realloc_func[0]();
}
