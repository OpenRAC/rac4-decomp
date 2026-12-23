/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050D780. */
#include "common.h"

extern s32 func_00403468(char *);
extern char *func_00403358(char *, char *, s32);
extern void func_00403440(void *);

void func_0040B300__pal(char **arg0) {
    char *p;
    s32 i;
    s32 len;

    p = *arg0;
    if (p == 0)
        return;
    for (i = 0; (*arg0)[i] != '.' && (*arg0)[i] != 0; i++)
        ;
    if ((*arg0)[i] == 0) {
        func_00403440(*arg0);
        *arg0 = 0;
    } else {
        len = func_00403468(*arg0 + i + 1) + 1;
        func_00403358(*arg0, *arg0 + i + 1, len);
    }
}
