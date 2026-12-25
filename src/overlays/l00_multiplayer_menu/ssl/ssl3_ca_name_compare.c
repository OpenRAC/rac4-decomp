/* Ported from func_L39_004C8068 in OpenRAC rac3-uya-decomp-pal (src/levels/39_multiplayer_menu/L39_004C8068.c, GPL-3): the rac3 contributors' C, renamed to rac4's symbols. */
/* cflags: -O2 -G0 */
#include "common.h"
#include "names/levels.h"
extern s32 func_004F7C70(void *, void *);

/* Compares the two X.509 names that the arguments point to, for ordering the CA name stack. */
s32 ssl3_ca_name_compare(void **left, void **right) {
    return func_004F7C70(*left, *right);
}
