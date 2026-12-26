/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 *buf;
    s32 unk4;
    s32 cap;
    s32 unkC;
    s32 unk10;
} Type1;

typedef struct {
    s32 count;
    Type1 e[1];
} Type2;

typedef struct {
    s64 *limbs;
    s32 top;
} Type3;

extern int bn_expand(int a1, int a2);
extern s32 bn_exp_recipe_build(u8 *dst, Type3 *src, s32 k);
extern u8 bn_exp_recipe_3[];
extern u8 bn_exp_recipe_17[];
extern u8 bn_exp_recipe_65537[];

/* Chooses the window size for an exponent, builds or reuses its sliding window recipe, and
   stores it in out. Returns the recipe length, or 0 for an empty exponent. */
s32 bn_exp_recipe_select(Type3 *exponent, u8 **out, s32 unused_arg, Type2 *ctx) {
    Type1 *ent = &ctx->e[ctx->count];
    u8 *p = 0;
    s32 n = exponent->top;
    s32 w = n << 6;
    s32 window, table_size, len, sz;
    s64 key;

    if (n == 0) {
        return 0;
    }
    if (n == 1) {
        key = *exponent->limbs;
        if (key == 0x10001) {
            p = bn_exp_recipe_65537;
        } else if (key == 0x11) {
            p = bn_exp_recipe_17;
        } else if (key == 3) {
            p = bn_exp_recipe_3;
        }
        window = 1;
        table_size = 1;
        w = 0x40;
    } else if (w >= 0x100) {
        window = 5;
        table_size = 0x10;
        w = 0xD;
    } else if (w >= 0x80) {
        window = 4;
        table_size = 8;
        w = 0x10;
    } else {
        window = 3;
        table_size = 4;
        w = 0x16;
    }
    sz = (n * w + 5) / 4;
    if (p == 0) {
        if (ent->cap < sz) {
            bn_expand((int)ent, sz);
        }
        p = ent->buf;
        len = bn_exp_recipe_build(p + 4, exponent, window) + 2;
        p[2] = window;
        p[3] = table_size;
        p[0] = len >> 8;
        p[1] = len;
    } else {
        len = 8;
    }
    *out = p;
    return len + 2;
}
