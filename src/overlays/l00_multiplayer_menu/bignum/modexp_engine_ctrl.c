/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void func_004FAD28(s32);
extern void *crypto_malloc();
extern void func_L00_00538098(void *, s32);
extern s32 bn_mont_ctx_set(void *arg0, void *arg1, s32 arg2);
extern s32 bn_exp_recipe_select(void *a0, u8 **out, s32 a2, void *a3);

/* Control entry of the modular exponentiation engine: request 1 sets the Montgomery modulus,
   request 3 stores a copy of the exponent recipe. Returns 0 on success, 1 on failure. */
s32 modexp_engine_ctrl(void *engine, void *value, s32 request, s32 flags, s32 ctx) {
    u8 *recipe;
    u8 *recipe_copy;
    s32 temp_s0;
    s32 set_ok;
    s32 old_recipe;
    u8 *mont;

    if (request == 1) {
        mont = *(u8 **)((u8 *)engine + 0x10);
        set_ok = bn_mont_ctx_set(mont, value, ctx);
        temp_s0 = *(s32 *)*(u8 **)engine;
        if (*(s32 *)((u8 *)value + 4) < temp_s0) {
            func_L00_00538098(mont + 0xC, temp_s0);
            func_L00_00538098(mont + 0x20, temp_s0);
        }
        return set_ok == 0;
    }
    if (request == 3) {
        temp_s0 = bn_exp_recipe_select(value, &recipe, flags, (void *)ctx);
        if (temp_s0 >= 2) {
            old_recipe = *(s32 *)((u8 *)engine + 0x14);
            if (old_recipe != 0) {
                func_004FAD28(old_recipe);
            }
            recipe_copy = crypto_malloc(temp_s0);
            *(u8 **)((u8 *)engine + 0x14) = recipe_copy;
            if (recipe_copy != 0) {
                libc_memcpy(recipe_copy, recipe, temp_s0);
                return 0;
            }
            return 1;
        }
    }
    return 1;
}
