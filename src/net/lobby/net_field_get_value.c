/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char _p0[4]; s32 type; char _p8[8]; u32 size; } FieldDefinition;
typedef struct { FieldDefinition *definition; void *value; } FieldRef;
extern void libc_memcpy(void *, void *, s32);
/* Copies the field's value to dst. size must equal the field size, or be at least it for type 0xB.
   Returns 0 or -21. */
s32 net_field_get_value(FieldRef *field, void *dst, u32 size) {
    FieldDefinition *in;
    if (field == 0) {
        return -0x15;
    }
    if (dst == 0) {
        return -0x15;
    }
    in = field->definition;
    if (in == 0) {
        return -0x15;
    }
    if (field->value == 0) {
        return -0x15;
    }
    if (in->size == 0) {
        return -0x15;
    }
    if (in->type == 0xB) {
        if (size < in->size) {
            return -0x15;
        }
    } else if (in->size != size) {
        return -0x15;
    }
    libc_memcpy(dst, field->value, size);
    return 0;
}
