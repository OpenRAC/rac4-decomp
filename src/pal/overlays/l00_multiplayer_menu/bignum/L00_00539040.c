/* cflags: @ee29 -O2 -G0 */
#include "pal/l00_hash_table.h"
#include "names/pal/levels.h"

typedef struct MethodObject MethodObject;
typedef struct {
    u8 pad00[0x14];
    s32 (*f14)(MethodObject *object);
} MethodTable;

struct MethodObject {
    MethodTable *methods;
    u8 pad04[0x4C];
    s32 heap_owned;
    u8 pad54[4];
};

extern void bn_mont_ctx_init(MethodObject *object);

/* Calls the method at offset 0x14 of the object's method table with the object and returns its
   result. */
s32 func_L00_00539040(MethodObject *object)
{
    return object->methods->f14(object);
}

/* Allocates and initializes a Montgomery context and marks it as heap-owned; returns null on
   failure. */
MethodObject *bn_mont_ctx_new(void)
{
    MethodObject *object = crypto_malloc(sizeof(*object));

    if (object == NULL) {
        return NULL;
    }
    bn_mont_ctx_init(object);
    object->heap_owned = 1;
    return object;
}
