#include "object_record_lookup.h"

extern void *func_00488D40(s32 object_class);

void *func_0046D428(s32 object_class, s32 selector, s32 unused)
{
    void *(*lookup)(s32, s32, s32 *);
    void *entry = func_00488D40(object_class);

    if (entry != NULL) {
        lookup = *(void *(**)(s32, s32, s32 *))((u8 *)entry + 0x10);
        if (lookup != NULL) {
            s32 actual_size;
            return lookup(object_class, selector, &actual_size);
        }
    }
    return NULL;
}
