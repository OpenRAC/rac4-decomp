/* cflags: @ee296 -O2 -G0 */
/* C from the PAL source L00_00533508 (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 pool_alloc_copy(s32, s32 *, s32, s32);
extern void des_set_odd_parity(s32);
extern s32 alg_register_pair(s32, s32, s32);
extern void entry_list_append(s32, const char *, s32);
extern char D_004A2FC0[];

/* Checks and stores an 8-byte record after preparing its slot. */
void crypto_obj_add_param_8_init(s32 arg0, s32 arg1) {
    s32 slot;
    if (pool_alloc_copy(arg0, &slot, arg1, 8) == 0) {
        des_set_odd_parity(slot);
        if (alg_register_pair(arg0, slot, 8) == 0) {
            entry_list_append(arg0, D_004A2FC0, slot);
        }
    }
}
