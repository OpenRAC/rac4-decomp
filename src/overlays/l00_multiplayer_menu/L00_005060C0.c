/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

/* C adapted from rac3-decomp func_L39_004CA2C0 */

extern s32 libc_strcmp(char *, char *);

/* Compares the second strings of two entries. */
s32 func_L00_005060C0(char ***arg0, char ***arg1) {
    char **x = *arg0;
    char **y = *arg1;
    return libc_strcmp(x[1], y[1]);
}
