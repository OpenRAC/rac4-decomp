/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004E09A0 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"




typedef struct S2_004E09A0 { u8 pad[8]; s32 count; } S2_004E09A0;
typedef struct S_004E09A0 { s32 f0; S2_004E09A0 *p; } S_004E09A0;
extern void func_L00_00535898(void *);
extern void crypto_free(void *);

/* Frees the object once its last index entry is released, then frees the entry. */
void obj_release_added_entry(void *entry) {
    S_004E09A0 *a = entry;
    if (--a->p->count == 0) {
        func_L00_00535898(a->p);
    }
    crypto_free(a);
}
