/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct { char _p0[0x10]; s32 f10; } In;
typedef struct { In *f0; void *f4; } Obj;
extern void libc_memcpy(void *, void *, s32);
/* Copies size bytes from the source into the field's value; size must equal the field size. Returns 0
   or -21. */
s32 func_01ED91C8(Obj *field, void *src, s32 size) {
    if (field == 0) {
        return -0x15;
    }
    if (src == 0) {
        return -0x15;
    }
    if (field->f0 == 0) {
        return -0x15;
    }
    if (field->f4 == 0) {
        return -0x15;
    }
    if (field->f0->f10 == 0) {
        return -0x15;
    }
    if (field->f0->f10 != size) {
        return -0x15;
    }
    libc_memcpy(field->f4, src, size);
    return 0;
}
