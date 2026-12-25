#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *(*crypto_malloc_func[])(void);

/* from rac3-decomp's func_001268A8 */
void *crypto_malloc(void) {
    return crypto_malloc_func[0]();
}
