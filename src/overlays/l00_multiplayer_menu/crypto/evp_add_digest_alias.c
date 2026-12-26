/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 OBJ_NAME_add(s32, s32, s32);

/* Adds alias as an alias of the digest name. */
void evp_add_digest_alias(s32 name, s32 alias) {
    OBJ_NAME_add(alias, 0x8001, name);
}
