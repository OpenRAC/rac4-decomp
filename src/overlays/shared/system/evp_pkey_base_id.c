/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 evp_pkey_type(s32);

/* Returns `evp_pkey_type` applied to the first word of the object, probably the base type of a
   key type. */
s32 evp_pkey_base_id(s32 *key) {
    return evp_pkey_type(*key);
}
