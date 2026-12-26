/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern int create_sema();

/* Fills a semaphore parameter block with the initial count, maximum count and option word, and
   creates the semaphore. */
s32 dnas_create_semaphore(s32 initial, s32 maximum, s32 option) {
    s32 params[6];
    libc_memset(params, 0, 0x18);
    params[2] = initial;
    params[1] = maximum;
    params[5] = option;
    return create_sema(params);
}
