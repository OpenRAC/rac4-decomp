#include "common.h"
#include "names/core.h"
#include "names/levels.h"

// Store arg1/arg2 and copy up to 0x33 chars of the name text (empty when null).

typedef struct MpWidgetDesc {
    char _p0[0x4];
    s32 id;
    s32 message;
    char name[0x33];
    char name_terminator;
} MpWidgetDesc;

extern void libc_strncpy(char *arg0, char *arg1, s32 arg2);

/* Fills a widget descriptor's header: id, message and a name of up to 0x33 characters (empty
   when null). */
void mp_widget_desc_set(MpWidgetDesc *desc, u32 id, s32 message, char *text) {
    desc->id = id;
    desc->message = message;
    if (text != 0) {
        libc_strncpy(desc->name, text, 0x33);
        desc->name_terminator = 0;
    } else {
        desc->name[0] = 0;
    }
}
