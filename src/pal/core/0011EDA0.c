/* cflags: -fno-opt-stack */
#include "common.h"

extern s32 D_00163EF4__pal[];
extern char *func_0011EDC8(s32 context, char *name, s32 *offset);

char *func_0011EDA0__pal(char *name)
{
    s32 offset;

    return func_0011EDC8(D_00163EF4__pal[0], name, &offset);
}
