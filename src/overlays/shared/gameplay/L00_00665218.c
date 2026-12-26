#include "common.h"
#include "names/levels.h"

extern u8 D_00329550[];
void moby_patches_apply(void *table);

/* Applies the record table at D_00329550 (`moby_patches_apply` returns nothing). */
void func_L00_00665218(void) {
    moby_patches_apply(D_00329550);
}
