/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Obj Obj;
typedef struct { char _p[0x28]; void (*print)(Obj *, char *); } Vt;
struct Obj { char _p[0x10]; Vt *vt; };
extern char system_error_report_rule[];
extern char str_error[];
void libc_sprintf(char *, char *, s32);
/* Prints the number x between two copies of a fixed string through the object's print method. */
void system_context_report_error(Obj *object, s32 value) {
    char text[0x80];
    object->vt->print(object, system_error_report_rule);
    libc_sprintf(text, str_error, value);
    object->vt->print(object, text);
    object->vt->print(object, system_error_report_rule);
}
