/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F48B8 (src/levels/39_multiplayer_menu/L39_004F48B8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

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
extern s32 lib_strlen(s32);
extern s32 crypto_pool_alloc(void *, void *, s32);
extern s32 pool_alloc_copy(void *, s32 *, s32, s32);
extern s32 func_003FE788(void *, s32 *, void *);
extern s32 entry_list_append(void *, void *, void *);

/* Builds a 0x28-byte record that names three algorithms and registers it in the context under entry_key.
 * Each of the three name strings (names->f0, f8, f10) is looked up in its own table (D_003CBB08, D_003CBB30, D_003CBB50); the second and third entries also get their parameter objects. Fails with 0x201 when the third entry has type 2 and the second is not type 6 or 7.
 * Parameters: entry_key is the key the record is stored under, ctx the pool context (flags at +0x2C get bit 3), names the five-word request.
 * Returns 0 or a library error code. */
s32 crypto_algorithm_set_create(void *entry_key, C *context, A *names) {
    E *first_algorithm;
    E *second_algorithm;
    E *third_algorithm;
    O *algorithm_set;
    s32 error;

    if ((error = func_003FFB80(&first_algorithm, D_003CBB08, names->f0)) != 0) return error;
    if ((error = func_003FFB80(&second_algorithm, D_003CBB30, names->f8)) != 0) return error;
    if ((error = func_003FFB80(&third_algorithm, D_003CBB50, names->f10)) != 0) return error;
    if (third_algorithm->type == 2 && second_algorithm->type != 6 && second_algorithm->type != 7) return 0x201;
    if ((error = crypto_pool_alloc(context, &algorithm_set, 0x28)) != 0) return error;
    algorithm_set->f20 = third_algorithm->type;
    if ((error = pool_alloc_copy(context, &algorithm_set->f0, names->f0, lib_strlen(names->f0) + 1)) != 0) return error;
    algorithm_set->f18 = (s32)first_algorithm->obj;
    if ((error = first_algorithm->obj->vt->f0(first_algorithm->obj, context, names->f4)) != 0) return error;
    if ((error = func_003FE788(context, &algorithm_set->f4, first_algorithm->obj)) != 0) return error;
    if ((error = pool_alloc_copy(context, &algorithm_set->f8, names->f8, lib_strlen(names->f8) + 1)) != 0) return error;
    algorithm_set->f24 = second_algorithm->type;
    algorithm_set->f1C = (s32)second_algorithm->obj;
    if ((error = second_algorithm->obj->vt->f0(second_algorithm->obj, context, names->fC)) != 0) return error;
    if ((error = func_003FE788(context, &algorithm_set->fC, second_algorithm->obj)) != 0) return error;
    if ((error = pool_alloc_copy(context, &algorithm_set->f10, names->f10, lib_strlen(names->f10) + 1)) != 0) return error;
    context->flags |= 8;
    return entry_list_append(context, entry_key, algorithm_set);
}
