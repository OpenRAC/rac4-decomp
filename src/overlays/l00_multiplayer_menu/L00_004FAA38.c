/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    s32 f0;
    char **f4;
} Type1;
extern char D_004AC500[];
extern char *D_00498E28[];
extern Type1 *D_L00_00498E94 __attribute__((section(".data")));

char *func_L00_004FAA38(s32 index) {
    char *name;

    if (index < 0)
        name = D_004AC500;
    else if (index < 27)
        name = D_00498E28[index];
    else if (D_L00_00498E94 == 0)
        name = D_004AC500;
    else if (index - 27 >= D_L00_00498E94->f0)
        name = D_004AC500;
    else
        name = D_L00_00498E94->f4[index - 27];
    return name;
}
