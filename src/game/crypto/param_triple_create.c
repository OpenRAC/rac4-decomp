/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F4D20 (src/levels/39_multiplayer_menu/L39_004F4C98.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
} ParamTriple;

extern s32 crypto_pool_alloc(void *, void *, s32);
extern s32 entry_list_append(void *, void *, void *);

/* Creates a 0x10-byte parameter of three numbers: the first must be at most 0x10, the second at most 0xFF and the third exactly 0x20, otherwise 0x21D is returned.
 * Parameters: key, ctx (pool context), values. Returns 0 or an error code. */
s32 param_triple_create(void *key, void *ctx, ParamTriple *values) {
    ParamTriple *copy;
    s32 err;

    if (values->f0 > 0x10 || values->f4 > 0xFF || values->f8 != 0x20) {
        return 0x21D;
    }
    err = crypto_pool_alloc(ctx, &copy, 0x10);
    if (err != 0) {
        return err;
    }
    copy->f0 = values->f0;
    copy->f4 = values->f4;
    copy->f8 = values->f8;
    return entry_list_append(ctx, key, copy);
}
