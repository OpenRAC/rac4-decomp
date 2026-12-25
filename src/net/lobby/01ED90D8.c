/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct { char _p0[0x10]; s32 f10; } In;
typedef struct { In *f0; void *f4; } Obj;
extern void libc_memcpy(void *, void *, s32);
/* Copies the value of the second field into the first; both must share a definition. Returns 0
   or -21. */
s32 func_01ED90D8(Obj *dst_field, Obj *src_field) {
    if (dst_field == 0) {
        return -0x15;
    }
    if (src_field == 0) {
        return -0x15;
    }
    if (dst_field->f0 == 0) {
        return -0x15;
    }
    if (dst_field->f0 != src_field->f0) {
        return -0x15;
    }
    if (dst_field->f4 == 0) {
        return -0x15;
    }
    if (src_field->f4 == 0) {
        return -0x15;
    }
    if (dst_field->f0->f10 == 0) {
        return -0x15;
    }
    libc_memcpy(dst_field->f4, src_field->f4, dst_field->f0->f10);
    return 0;
}
