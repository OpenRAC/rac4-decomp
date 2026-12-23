/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F48B8 (src/levels/39_multiplayer_menu/L39_004F48B8.c, GPL-3.0), the same code in both games. */
#include "common.h"

typedef struct V V;
typedef struct {
    s32 (*f0)(V *, void *, s32);
} VT;
struct V { VT *vt; };
typedef struct { s32 f0; s32 type; V *obj; } E;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } A;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} O;
typedef struct { u8 pad[0x2C]; s32 flags; } C;

extern s32 D_003CBB08[];
extern s32 D_003CBB30[];
extern s32 D_003CBB50[];
extern s32 func_003FFB80(E **, void *, s32);
extern s32 func_00403468(s32);
extern s32 func_003FE8B0(void *, void *, s32);
extern s32 func_003FE928(void *, s32 *, s32, s32);
extern s32 func_003FE788(void *, s32 *, void *);
extern s32 func_003FE6F0(void *, void *, void *);

/* Builds a 0x28-byte record that names three algorithms and registers it in the context under entry_key.
 * Each of the three name strings (names->f0, f8, f10) is looked up in its own table (D_003CBB08, D_003CBB30, D_003CBB50); the second and third entries also get their parameter objects. Fails with 0x201 when the third entry has type 2 and the second is not type 6 or 7.
 * Parameters: entry_key is the key the record is stored under, ctx the pool context (flags at +0x2C get bit 3), names the five-word request.
 * Returns 0 or a library error code. */
s32 func_003FCED8(void *entry_key, C *ctx, A *names) {
    E *first;
    E *second;
    E *third;
    O *set;
    s32 err;

    if ((err = func_003FFB80(&first, D_003CBB08, names->f0)) != 0) return err;
    if ((err = func_003FFB80(&second, D_003CBB30, names->f8)) != 0) return err;
    if ((err = func_003FFB80(&third, D_003CBB50, names->f10)) != 0) return err;
    if (third->type == 2 && second->type != 6 && second->type != 7) return 0x201;
    if ((err = func_003FE8B0(ctx, &set, 0x28)) != 0) return err;
    set->f20 = third->type;
    if ((err = func_003FE928(ctx, &set->f0, names->f0, func_00403468(names->f0) + 1)) != 0) return err;
    set->f18 = (s32)first->obj;
    if ((err = first->obj->vt->f0(first->obj, ctx, names->f4)) != 0) return err;
    if ((err = func_003FE788(ctx, &set->f4, first->obj)) != 0) return err;
    if ((err = func_003FE928(ctx, &set->f8, names->f8, func_00403468(names->f8) + 1)) != 0) return err;
    set->f24 = second->type;
    set->f1C = (s32)second->obj;
    if ((err = second->obj->vt->f0(second->obj, ctx, names->fC)) != 0) return err;
    if ((err = func_003FE788(ctx, &set->fC, second->obj)) != 0) return err;
    if ((err = func_003FE928(ctx, &set->f10, names->f10, func_00403468(names->f10) + 1)) != 0) return err;
    ctx->flags |= 8;
    return func_003FE6F0(ctx, entry_key, set);
}
