/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char _p0[0x10]; s32 size; } FieldDefinition;
typedef struct { FieldDefinition *definition; void *value; } FieldRef;
extern void libc_memcpy(void *, void *, s32);
/* Copies the value of the second field into the first; both must share a definition. Returns 0
   or -21. */
s32 net_field_copy(FieldRef *dst_field, FieldRef *src_field) {
    if (dst_field == 0) {
        return -0x15;
    }
    if (src_field == 0) {
        return -0x15;
    }
    if (dst_field->definition == 0) {
        return -0x15;
    }
    if (dst_field->definition != src_field->definition) {
        return -0x15;
    }
    if (dst_field->value == 0) {
        return -0x15;
    }
    if (src_field->value == 0) {
        return -0x15;
    }
    if (dst_field->definition->size == 0) {
        return -0x15;
    }
    libc_memcpy(dst_field->value, src_field->value, dst_field->definition->size);
    return 0;
}
