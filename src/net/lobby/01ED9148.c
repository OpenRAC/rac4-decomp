/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct { char _p0[4]; s32 f4; char _p8[8]; u32 f10; } In;
typedef struct { In *f0; void *f4; } Obj;
extern void libc_memcpy(void *, void *, s32);
/* Copies the field's value to dst. size must equal the field size, or be at least it for type 0xB.
   Returns 0 or -21. */
s32 func_01ED9148(Obj *field, void *dst, u32 size) {
    In *in;
    if (field == 0) {
        return -0x15;
    }
    if (dst == 0) {
        return -0x15;
    }
    in = field->f0;
    if (in == 0) {
        return -0x15;
    }
    if (field->f4 == 0) {
        return -0x15;
    }
    if (in->f10 == 0) {
        return -0x15;
    }
    if (in->f4 == 0xB) {
        if (size < in->f10) {
            return -0x15;
        }
    } else if (in->f10 != size) {
        return -0x15;
    }
    libc_memcpy(dst, field->f4, size);
    return 0;
}
