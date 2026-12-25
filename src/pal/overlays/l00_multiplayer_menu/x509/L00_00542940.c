/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F40C8. */
#include "pal/l00_hash_table.h"
#include "names/pal/levels.h"

typedef struct PalMenuSharedObject PalMenuSharedObject;

typedef struct {
    PalMenuSharedObject *first;
    void *second;
} PalMenuObjectPair;

extern void func_L00_00535D98(PalMenuSharedObject *);
extern void ASN1_TYPE_free(s32);

void func_L00_00542940(PalMenuObjectPair *pair)
{
    if (pair != NULL) {
        func_L00_00535D98(pair->first);
        ASN1_TYPE_free((s32)pair->second);
        crypto_free(pair);
    }
}
