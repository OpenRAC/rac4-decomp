/* Ported from func_L39_004BEE70 in OpenRAC rac3-decomp (src/levels/39_multiplayer_menu/L39_004BEE70.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"

/* OpenSSL 0.9.4's func_L39_004BEE70 (mem.c: malloc_locked_func 0046489C, free_locked_func 004648A0,
   malloc_func 004648A4, realloc_func 004648A8, free_func 004648AC) */
extern char *(*D_00498E9C)(void) __attribute__((section(".data")));
extern void (*D_00498EA0)(void) __attribute__((section(".data")));
extern char *(*D_00498EA4)(void) __attribute__((section(".data")));
extern char *(*D_00498EA8[4])(void);
extern void (*D_00498EAC)(void) __attribute__((section(".data")));

void func_L00_004FAC70(char *(*m)(void), char *(*r)(void), void (*f)(void)) {
    if (m == 0 || r == 0 || f == 0) {
        return;
    }
    D_00498EA4 = m;
    D_00498EA8[0] = r;
    D_00498EAC = f;
    D_00498E9C = m;
    D_00498EA0 = f;
}
