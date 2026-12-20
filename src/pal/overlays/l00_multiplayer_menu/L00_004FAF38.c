/* cflags: -O2 -G8 @ee29 @eeas */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BEC38. */
#include "common.h"

typedef struct {
    s32 num;
    char **data;
} STK;

extern char D_L00_004AC500[];
extern char *D_L00_00498E28[];
extern STK *D_L00_00498E94[];

char *func_L00_004FAF38(s32 n) {
    char *r;

    if (n < 0)
        r = D_L00_004AC500;
    else if (n < 27)
        r = D_L00_00498E28[n];
    else if (D_L00_00498E94[0] == 0)
        r = D_L00_004AC500;
    else if (n - 27 >= D_L00_00498E94[0]->num)
        r = D_L00_004AC500;
    else
        r = D_L00_00498E94[0]->data[n - 27];
    return r;
}
