/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

s32 alg_call_init_if_unset(void *arg0, s32 (**arg1)(void *, s32), s32 arg2);
extern char D_004A2FC8[];

/* Stores the address of the table D_004A2FC8 in *arg0 and returns 1.
 * Parameter arg0 receives the table. */
s32 func_L00_005330C0(void **out) {
    *out = D_004A2FC8;
    return 1;
}
