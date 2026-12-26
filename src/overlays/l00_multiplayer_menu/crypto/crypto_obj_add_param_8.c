/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

/* PAL donor: src/pal/game/crypto/des_key_load.c (85133d8c). */
extern s32 pool_alloc_copy(s32, s32 *, s32, s32);
extern s32 alg_register_pair(s32, s32, s32);
extern void entry_list_append(s32, const char *, s32);
extern char des_key_info_type_l00[];

/* Checks and stores an eight-byte record. */
void crypto_obj_add_param_8(s32 arg0, s32 arg1) {
    s32 slot;
    if (pool_alloc_copy(arg0, &slot, arg1, 8) == 0 && alg_register_pair(arg0, slot, 8) == 0) {
        entry_list_append(arg0, des_key_info_type_l00, slot);
    }
}
