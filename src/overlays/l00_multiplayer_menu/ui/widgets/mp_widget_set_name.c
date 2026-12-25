/* C adapted from rac3-decomp func_L39_0067F8B0 (commit cd0e7c20fd8a). */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern char *libc_strncpy(char *, char *, s32);

/* Copies up to 0x33 characters of the name into the widget, unless the name is null. */
void mp_widget_set_name(char *widget, char *name)
{
    if (name != NULL) {
        libc_strncpy(widget + 0x18, name, 0x33);
        widget[0x4B] = 0;
    }
}
