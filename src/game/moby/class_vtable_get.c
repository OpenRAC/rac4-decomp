#include "object_record_lookup.h"
#include "names/game.h"

extern void *class_vtable_table_lookup(s32 object_class);

/* Returns the table of the given kind for an object class from the class's lookup function, or
   null. */
void *class_vtable_get(s32 object_class, s32 kind, s32 unused)
{
    void *(*lookup)(s32, s32, s32 *);
    void *entry = class_vtable_table_lookup(object_class);

    if (entry != NULL) {
        lookup = *(void *(**)(s32, s32, s32 *))((u8 *)entry + 0x10);
        if (lookup != NULL) {
            s32 actual_size;
            return lookup(object_class, kind, &actual_size);
        }
    }
    return NULL;
}
