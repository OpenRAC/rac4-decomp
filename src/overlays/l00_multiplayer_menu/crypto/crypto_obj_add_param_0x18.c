/* cflags: @ee296 -O2 -G0 */
/* C from the PAL source L00_00533368 (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 pool_alloc_copy(s32, s32 *, s32, s32);
extern s32 alg_register_pair(s32, s32, s32);
extern void entry_list_append(s32, const char *, s32);
extern char D_004A2FB0[];

/* Checks and stores a 0x18-byte record. */
void crypto_obj_add_param_0x18(s32 arg0, s32 arg1) {
    s32 slot;
    if (pool_alloc_copy(arg0, &slot, arg1, 0x18) == 0 &&
        alg_register_pair(arg0, slot, 0x18) == 0) {
        entry_list_append(arg0, D_004A2FB0, slot);
    }
}
