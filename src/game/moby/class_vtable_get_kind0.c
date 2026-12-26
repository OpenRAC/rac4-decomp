#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"

/* Forwards arg0 to `class_vtable_get` with selector zero and arg1 as the unused third argument. */
void *class_vtable_get_kind0(s32 arg0, s32 arg1) {
    return class_vtable_get(arg0, 0, arg1);
}
