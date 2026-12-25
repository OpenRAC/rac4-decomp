#include "common.h"
#include "names/levels.h"

s32 obj_name_get();

/* Looks up a cipher by name in the object name table (type 2). */
s32 evp_get_cipher_by_name(s32 name) {
    return obj_name_get(name, 2);
}
