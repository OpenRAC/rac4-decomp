/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_004BEE70. */
typedef void *(*MenuAllocate)(u32);
typedef void *(*MenuResize)(void *, u32, u32);
typedef void (*MenuRelease)(void *);

extern MenuAllocate D_L00_00498E9C __attribute__((section(".data")));
extern MenuRelease D_L00_00498EA0 __attribute__((section(".data")));
extern MenuAllocate crypto_malloc_func __attribute__((section(".data")));
extern MenuResize crypto_realloc_func[];
extern MenuRelease D_L00_00498EAC __attribute__((section(".data")));

/* Installs the allocate, reallocate and free functions used by the library, ignoring the call
   when any is null. */
void CRYPTO_set_mem_functions(MenuAllocate allocate, MenuResize resize, MenuRelease release)
{
    if (allocate == NULL || resize == NULL || release == NULL) {
        return;
    }
    crypto_malloc_func = allocate;
    crypto_realloc_func[0] = resize;
    D_L00_00498EAC = release;
    D_L00_00498E9C = allocate;
    D_L00_00498EA0 = release;
}
