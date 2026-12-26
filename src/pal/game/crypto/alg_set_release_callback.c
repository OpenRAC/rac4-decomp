/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

struct RecordStorage;

typedef struct {
    char _p0[8];
    void (*f8)(struct RecordStorage *);
} Methods;

extern void rsa_public_key_free(struct RecordStorage *);

/* Sets the object's release callback to `rsa_public_key_free` and returns 0. */
s32 alg_set_release_callback(Methods *methods)
{
    methods->f8 = rsa_public_key_free;
    return 0;
}
