/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_004BEE70. */
typedef void *(*MenuAllocate)(u32);
typedef void *(*MenuResize)(void *, u32, u32);
typedef void (*MenuRelease)(void *);

extern MenuAllocate crypto_malloc_locked_func __attribute__((section(".data")));
extern MenuRelease crypto_free_locked_func __attribute__((section(".data")));
extern MenuAllocate crypto_malloc_func __attribute__((section(".data")));
extern MenuResize crypto_realloc_func[];
extern MenuRelease crypto_free_func_l00 __attribute__((section(".data")));

/* Installs the allocate, reallocate and free functions used by the library, ignoring the call
   when any is null. */
void CRYPTO_set_mem_functions(MenuAllocate allocate, MenuResize resize, MenuRelease release)
{
    if (allocate == NULL || resize == NULL || release == NULL) {
        return;
    }
    crypto_malloc_func = allocate;
    crypto_realloc_func[0] = resize;
    crypto_free_func_l00 = release;
    crypto_malloc_locked_func = allocate;
    crypto_free_locked_func = release;
}
