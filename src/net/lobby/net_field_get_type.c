/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; s32 type; } FieldDefinition;
typedef struct { FieldDefinition *definition; } NetField;
/* Returns the type of the field's definition, or 0 for null. */
s32 net_field_get_type(NetField *field) {
    if (field == 0) {
        return 0;
    }
    return field->definition->type;
}
