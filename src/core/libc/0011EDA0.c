/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_impure_ptr[];
extern char *libc_findenv_r(s32 context, char *name, s32 *offset);

/* Looks a name up in the environment of the current context. */
char *func_0011EDA0(char *name) {
    s32 offset;

    return libc_findenv_r(libc_impure_ptr[0], name, &offset);
}
