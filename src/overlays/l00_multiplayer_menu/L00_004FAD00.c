#include "common.h"
#include "names/level_00.h"

extern void *(*crypto_realloc_func[])(void);
/* from rac3-decomp's func_001268A8 */
void *func_L00_004FAD00(void)
{
    return crypto_realloc_func[0]();
}
