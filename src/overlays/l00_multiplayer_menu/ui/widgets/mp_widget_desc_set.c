#include "common.h"
#include "names/core.h"
#include "names/levels.h"

// Store arg1/arg2 and copy up to 0x33 chars of the name text (empty when null).

typedef struct Type1 {
    char _p0[0x4];
    s32 f4;
    s32 f8;
    char fC[0x33];
    char f3F;
} Type1;

extern void libc_strncpy(char *arg0, char *arg1, s32 arg2);

/* Fills a widget descriptor's header: id, message and a name of up to 0x33 characters (empty
   when null). */
void mp_widget_desc_set(Type1 *desc, u32 id, s32 message, char *text) {
    desc->f4 = id;
    desc->f8 = message;
    if (text != 0) {
        libc_strncpy(desc->fC, text, 0x33);
        desc->f3F = 0;
    } else {
        desc->fC[0] = 0;
    }
}
