/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

/* PAL donor: src/pal/overlays/l00_multiplayer_menu/crypto/003FF980.c (85133d8c). */
extern s32 pool_alloc_copy(s32, s32 *, s32, s32);
extern s32 alg_register_pair(s32, s32, s32);
extern void entry_list_append(s32, const char *, s32);
extern char D_L00_004A2FB8[];

/* Checks and stores an eight-byte record. */
void func_L00_00532F30(s32 arg0, s32 arg1) {
    s32 slot;
    if (pool_alloc_copy(arg0, &slot, arg1, 8) == 0 && alg_register_pair(arg0, slot, 8) == 0) {
        entry_list_append(arg0, D_L00_004A2FB8, slot);
    }
}
