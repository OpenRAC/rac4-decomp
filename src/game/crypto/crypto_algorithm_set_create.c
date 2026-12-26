/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F48B8 (src/levels/39_multiplayer_menu/L39_004F48B8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Algorithm Algorithm;
typedef struct {
    s32 (*f0)(Algorithm *, void *, s32);
} AlgorithmVtable;
struct Algorithm { AlgorithmVtable *vt; };
typedef struct { s32 f0; s32 type; Algorithm *obj; } AlgorithmEntry;
typedef struct { s32 first_name; s32 first_parameters; s32 second_name; s32 second_parameters; s32 third_name; } AlgorithmNames;
typedef struct {
    s32 first_name;
    s32 first_entry;
    s32 second_name;
    s32 second_entry;
    s32 third_name;
    s32 f14;
    s32 first_object;
    s32 second_object;
    s32 third_type;
    s32 second_type;
} AlgorithmSet;
typedef struct { u8 pad[0x2C]; s32 flags; } CryptoContext;

extern s32 crypto_first_algorithm_names[];
extern s32 crypto_second_algorithm_names[];
extern s32 crypto_third_algorithm_names[];
extern s32 alg_find_by_name(AlgorithmEntry **, void *, s32);
extern s32 lib_strlen(s32);
extern s32 crypto_pool_alloc(void *, void *, s32);
extern s32 pool_alloc_copy(void *, s32 *, s32, s32);
extern s32 entry_list_find(void *, s32 *, void *);
extern s32 entry_list_append(void *, void *, void *);

/* Builds a 0x28-byte record that names three algorithms and registers it in the context under entry_key.
 * Each of the three name strings (names->f0, f8, f10) is looked up in its own table (`crypto_first_algorithm_names`, `crypto_second_algorithm_names`, `crypto_third_algorithm_names`); the second and third entries also get their parameter objects. Fails with 0x201 when the third entry has type 2 and the second is not type 6 or 7.
 * Parameters: entry_key is the key the record is stored under, ctx the pool context (flags at +0x2C get bit 3), names the five-word request.
 * Returns 0 or a library error code. */
s32 crypto_algorithm_set_create(void *entry_key, CryptoContext *context, AlgorithmNames *names) {
    AlgorithmEntry *first_algorithm;
    AlgorithmEntry *second_algorithm;
    AlgorithmEntry *third_algorithm;
    AlgorithmSet *algorithm_set;
    s32 error;

    if ((error = alg_find_by_name(&first_algorithm, crypto_first_algorithm_names, names->first_name)) != 0) return error;
    if ((error = alg_find_by_name(&second_algorithm, crypto_second_algorithm_names, names->second_name)) != 0) return error;
    if ((error = alg_find_by_name(&third_algorithm, crypto_third_algorithm_names, names->third_name)) != 0) return error;
    if (third_algorithm->type == 2 && second_algorithm->type != 6 && second_algorithm->type != 7) return 0x201;
    if ((error = crypto_pool_alloc(context, &algorithm_set, 0x28)) != 0) return error;
    algorithm_set->third_type = third_algorithm->type;
    if ((error = pool_alloc_copy(context, &algorithm_set->first_name, names->first_name, lib_strlen(names->first_name) + 1)) != 0) return error;
    algorithm_set->first_object = (s32)first_algorithm->obj;
    if ((error = first_algorithm->obj->vt->f0(first_algorithm->obj, context, names->first_parameters)) != 0) return error;
    if ((error = entry_list_find(context, &algorithm_set->first_entry, first_algorithm->obj)) != 0) return error;
    if ((error = pool_alloc_copy(context, &algorithm_set->second_name, names->second_name, lib_strlen(names->second_name) + 1)) != 0) return error;
    algorithm_set->second_type = second_algorithm->type;
    algorithm_set->second_object = (s32)second_algorithm->obj;
    if ((error = second_algorithm->obj->vt->f0(second_algorithm->obj, context, names->second_parameters)) != 0) return error;
    if ((error = entry_list_find(context, &algorithm_set->second_entry, second_algorithm->obj)) != 0) return error;
    if ((error = pool_alloc_copy(context, &algorithm_set->third_name, names->third_name, lib_strlen(names->third_name) + 1)) != 0) return error;
    context->flags |= 8;
    return entry_list_append(context, entry_key, algorithm_set);
}
