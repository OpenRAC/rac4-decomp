/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0x40];
    char *f40;
} Object;

extern char D_003CD3B0[];
extern char D_003CD3B8[];
extern void *lib_malloc(s32);
extern void rsa_object_init(Object *, s32, char *);

/* Creates a padding object with the D_003CD3B0 method table, allocating it when object is null.
   Returns it, or null. */
Object *rsa_pad_object_new(Object *object, s32 pool)
{
    if (object == NULL) {
        object = lib_malloc(0x44);
        if (object == NULL) {
            return NULL;
        }
    }
    rsa_object_init(object, pool, D_003CD3B8);
    object->f40 = D_003CD3B0;
    return object;
}
