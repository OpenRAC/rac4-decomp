/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004E09A0 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"




typedef struct AddedObject { u8 pad[8]; s32 count; } AddedObject;
typedef struct AddedObjectEntry { s32 f0; AddedObject *p; } AddedObjectEntry;
extern void asn1_object_free(void *);
extern void crypto_free(void *);

/* Frees the object once its last index entry is released, then frees the entry. */
void obj_release_added_entry(void *entry) {
    AddedObjectEntry *a = entry;
    if (--a->p->count == 0) {
        asn1_object_free(a->p);
    }
    crypto_free(a);
}
