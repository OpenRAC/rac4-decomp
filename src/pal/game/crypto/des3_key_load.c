/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 pool_alloc_copy(s32, s32 *, s32, s32);
extern s32 alg_register_pair(s32, s32, s32);
extern void entry_list_append(s32, const char *, s32);
extern char des3_key_type[];

/* Checks and stores a 0x18-byte record. */
void des3_key_load(s32 arg0, s32 arg1) {
    s32 slot;
    if (pool_alloc_copy(arg0, &slot, arg1, 0x18) == 0 &&
        alg_register_pair(arg0, slot, 0x18) == 0) {
        entry_list_append(arg0, des3_key_type, slot);
    }
}
