#include "common.h"
#include "names/levels.h"

s32 obj_name_get();

/* Looks up a name in the library name table as kind 1 (through `obj_name_get`) and returns
   the result. */
s32 obj_name_get_digest(s32 name) {
    return obj_name_get(name, 1);
}
