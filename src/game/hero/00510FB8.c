#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *moby_resolve_from_parents(void *);
extern s32 object_id_type_mask;
extern s32 object_id_type_shift;

/* Returns the object from `moby_resolve_from_parents` if it is non-null and its masked word, shifted by `object_id_type_shift`, is zero; otherwise NULL. */
s32 *func_00510FB8(void *object) {
    s32 *var_v0;

    var_v0 = moby_resolve_from_parents(object);
    if (var_v0 != NULL) {
        if (((u32)(*var_v0 & object_id_type_mask) >> object_id_type_shift) == 0) {
            return var_v0;
        }
    }
    return NULL;
}
