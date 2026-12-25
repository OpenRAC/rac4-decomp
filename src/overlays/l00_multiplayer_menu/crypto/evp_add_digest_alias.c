/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_0051C290(s32, s32, s32);

/* Adds alias as an alias of the digest name. */
void evp_add_digest_alias(s32 name, s32 alias) {
    func_L00_0051C290(alias, 0x8001, name);
}
