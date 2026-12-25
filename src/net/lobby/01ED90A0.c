/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; s32 f4; } In;
typedef struct { In *f0; } Obj;
/* Returns the type of the field's definition, or 0 for null. */
s32 func_01ED90A0(Obj *field) {
    if (field == 0) {
        return 0;
    }
    return field->f0->f4;
}
