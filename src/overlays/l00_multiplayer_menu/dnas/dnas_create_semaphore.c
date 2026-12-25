/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern int func_00126BA0();

/* Fills a semaphore parameter block with the initial count, maximum count and option word, and
   creates the semaphore. */
void dnas_create_semaphore(s32 initial, s32 maximum, s32 option) {
    s32 params[6];
    libc_memset(params, 0, 0x18);
    params[2] = initial;
    params[1] = maximum;
    params[5] = option;
    func_00126BA0(params);
}
