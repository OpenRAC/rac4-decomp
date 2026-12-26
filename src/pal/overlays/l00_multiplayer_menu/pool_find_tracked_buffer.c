/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004F6368. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct S { void *p; s32 n; } S;
typedef struct E { void *h; s32 n; void *fn; } E;
typedef struct T { u32 n; s32 pad; E *e; } T;

S *pool_find_tracked_buffer(void *a0, void *a1)
{
    T *t = a0;
    u32 n;
    E *e;

    if (a1 == 0) {
        return 0;
    }
    n = t->n;
    e = t->e;
    while (n-- > 0) {
        if (e->h == a1) {
            return (S *)e;
        }
        e++;
    }
    return 0;
}
