/* cflags: @ee29 -O2 -G0 */
#include "pal/l00_hash_table.h"
#include "names/pal/levels.h"

typedef struct PalMenuHandleObject PalMenuHandleObject;
typedef struct {
    u8 pad00[0x14];
    s32 (*f14)(PalMenuHandleObject *object);
} PalMenuHandleOps;

struct PalMenuHandleObject {
    PalMenuHandleOps *methods;
    u8 pad04[0x4C];
    s32 f50;
    u8 pad54[4];
};

extern void bn_mont_ctx_init(PalMenuHandleObject *object);

/* Calls the method at offset 0x14 of the object's method table with the object and returns its
   result. */
s32 func_L00_00539040(PalMenuHandleObject *object)
{
    return object->methods->f14(object);
}

/* Allocates and initializes a Montgomery context and marks it as heap-owned; returns null on
   failure. */
PalMenuHandleObject *bn_mont_ctx_new(void)
{
    PalMenuHandleObject *object = func_L00_004FB1D8(sizeof(*object));

    if (object == NULL) {
        return NULL;
    }
    bn_mont_ctx_init(object);
    object->f50 = 1;
    return object;
}
