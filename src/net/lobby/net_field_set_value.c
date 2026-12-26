/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char _p0[0x10]; s32 size; } FieldDefinition;
typedef struct { FieldDefinition *definition; void *value; } FieldRef;
extern void libc_memcpy(void *, void *, s32);
/* Copies size bytes from the source into the field's value; size must equal the field size. Returns 0
   or -21. */
s32 net_field_set_value(FieldRef *field, void *src, s32 size) {
    if (field == 0) {
        return -0x15;
    }
    if (src == 0) {
        return -0x15;
    }
    if (field->definition == 0) {
        return -0x15;
    }
    if (field->value == 0) {
        return -0x15;
    }
    if (field->definition->size == 0) {
        return -0x15;
    }
    if (field->definition->size != size) {
        return -0x15;
    }
    libc_memcpy(field->value, src, size);
    return 0;
}
