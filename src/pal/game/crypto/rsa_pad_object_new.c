/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    char _p0[0x40];
    char *methods;
} RsaPadder;

extern char rsa_padding_vtable[];
extern char D_003CD3B8[];
extern void *lib_malloc(s32);
extern void rsa_object_init(RsaPadder *, s32, char *);

/* Creates a padding object with the `rsa_padding_vtable` method table, allocating it when object is null.
   Returns it, or null. */
RsaPadder *rsa_pad_object_new(RsaPadder *object, s32 pool)
{
    if (object == NULL) {
        object = lib_malloc(0x44);
        if (object == NULL) {
            return NULL;
        }
    }
    rsa_object_init(object, pool, D_003CD3B8);
    object->methods = rsa_padding_vtable;
    return object;
}
