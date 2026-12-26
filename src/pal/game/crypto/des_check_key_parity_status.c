/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern void mem_copy_checked(void *, void *, s32);
extern void des_set_odd_parity(void *);
extern s32 mem_compare_checked(void *, void *, s32);
extern void mem_set_checked(void *, s32, s32);

/* Returns 0x21E when any of the 8 key bytes does not already have odd parity, else 0. */
s32 des_check_key_parity_status(void *key)
{
    char fixed_key[8];
    s32 result;

    mem_copy_checked(fixed_key, key, 8);
    des_set_odd_parity(fixed_key);
    result = mem_compare_checked(fixed_key, key, 8) != 0 ? 0x21E : 0;
    mem_set_checked(fixed_key, 0, 8);
    return result;
}
