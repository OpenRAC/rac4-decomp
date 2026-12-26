#include "common.h"
#include "names/game.h"

typedef struct Object Object;
typedef struct {
    u8 prefix[0x14];
    s32 (*supports)(Object *, u32);
} Vtable;
typedef struct {
    f32 x, y;
} Pair;
struct Object {
    u32 first;
    u8 flags;
    u8 reserved[3];
    Vtable *vtable;
    u32 options;
    f32 scale;
    Pair position, size, offset;
    u32 spare, first_handle, second_handle;
};
extern s32 ui_widget_copy(Object *, const Object *);
/* Copies the base element fields from source to destination when the source passes the base type
   check; returns 1, otherwise 0. */
s32 gui_element_copy(Object *destination, Object *source)
{
    if (source->vtable->supports(source, 1)) {
        ui_widget_copy(destination, source);
        destination->options = source->options;
        destination->scale = source->scale;
        destination->position = source->position;
        destination->size = source->size;
        destination->offset = source->offset;
        destination->first_handle = source->first_handle;
        destination->second_handle = source->second_handle;
        return 1;
    }
    return 0;
}
