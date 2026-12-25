/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

struct RecordStorage;

typedef struct {
    char _p0[8];
    void (*f8)(struct RecordStorage *);
} Methods;

extern void func_004094E0__pal(struct RecordStorage *);

/* Sets the object's release callback to func_004094E0__pal and returns 0. */
s32 alg_set_release_callback(Methods *methods)
{
    methods->f8 = func_004094E0__pal;
    return 0;
}
