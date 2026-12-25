/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct Obj Obj;
typedef struct { char _p[0x28]; void (*print)(Obj *, char *); } Vt;
struct Obj { char _p[0x10]; Vt *vt; };
extern char D_0019C310[];
extern char D_0019C320[];
void libc_sprintf(char *, char *, s32);
/* Prints the number x between two copies of a fixed string through the object's print method. */
void func_00156430(Obj *object, s32 value) {
    char text[0x80];
    object->vt->print(object, D_0019C310);
    libc_sprintf(text, D_0019C320, value);
    object->vt->print(object, text);
    object->vt->print(object, D_0019C310);
}
