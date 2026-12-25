/* Ported from func_L39_004BEE70 in OpenRAC rac3-decomp (src/levels/39_multiplayer_menu/L39_004BEE70.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* OpenSSL 0.9.4's func_L39_004BEE70 (mem.c: malloc_locked_func 0046489C, free_locked_func 004648A0,
   malloc_func 004648A4, realloc_func 004648A8, free_func 004648AC) */
extern char *(*crypto_malloc_locked_func)(void) __attribute__((section(".data")));
extern void (*crypto_free_locked_func)(void) __attribute__((section(".data")));
extern char *(*crypto_malloc_func)(void) __attribute__((section(".data")));
extern char *(*crypto_realloc_func[4])(void);
extern void (*crypto_free_func)(void) __attribute__((section(".data")));

/* Installs the allocate, reallocate and free functions used by the library, ignoring the call
   when any is null. */
void CRYPTO_set_mem_functions(char *(*malloc_fn)(void), char *(*realloc_fn)(void), void (*free_fn)(void)) {
    if (malloc_fn == 0 || realloc_fn == 0 || free_fn == 0) {
        return;
    }
    crypto_malloc_func = malloc_fn;
    crypto_realloc_func[0] = realloc_fn;
    crypto_free_func = free_fn;
    crypto_malloc_locked_func = malloc_fn;
    crypto_free_locked_func = free_fn;
}
