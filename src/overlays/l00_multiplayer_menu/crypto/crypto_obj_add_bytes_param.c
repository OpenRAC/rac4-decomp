/* cflags: @ee296 -O2 -G0 */
/* C from the PAL source L00_005335D8 (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct { s32 contents; s32 length; } ByteRecord;
extern s32 pool_alloc_copy(s32, s32 *, s32, s32);
extern void alg_register_pair(s32, s32, s32);

/* Checks and stores a record whose size is in the input. */
void crypto_obj_add_bytes_param(s32 arg0, ByteRecord *arg1) {
    s32 slot;
    if (pool_alloc_copy(arg0, &slot, arg1->contents, arg1->length) == 0) {
        alg_register_pair(arg0, slot, arg1->length);
    }
}
