/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void func_004FAD28(s32);
extern s32 crypto_add_lock(s32, s32, s32, void *, s32);
extern void evp_pkey_free_data(s32);
extern u8 str_p_lib_c[];
/* Drops a reference to a key and on the last one destroys its data and frees it. */
void evp_pkey_free(s32 pkey) {
    if (pkey == 0) return;
    if (crypto_add_lock(pkey + 8, -1, 0xA, str_p_lib_c, 0xF2) > 0) return;
    evp_pkey_free_data(pkey);
    func_004FAD28(pkey);
}
