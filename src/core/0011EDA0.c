/* cflags: -fno-opt-stack */
#include "common.h"

extern s32 D_00163E74[];
extern char *func_0011EDC8(s32 context, char *name, s32 *offset);

/* Looks a name up in the environment of the current context. */
char *func_0011EDA0(char *name) {
    s32 offset;

    return func_0011EDC8(D_00163E74[0], name, &offset);
}
