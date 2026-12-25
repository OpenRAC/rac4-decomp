/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct { s32 f0; s32 f4; } Type1;
extern s32 pool_alloc_copy(s32, s32 *, s32, s32);
extern void alg_register_pair(s32, s32, s32);

/* Checks and stores a record whose size is in the input. */
void func_003FFB28__pal(s32 arg0, Type1 *arg1) {
    s32 slot;
    if (pool_alloc_copy(arg0, &slot, arg1->f0, arg1->f4) == 0) {
        alg_register_pair(arg0, slot, arg1->f4);
    }
}
