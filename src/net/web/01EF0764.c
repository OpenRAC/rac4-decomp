/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x2020];
    s32 f2020;
};

void libc_memset(void *, s32, s32);

/* Clears a history of 32 addresses and sets its count to 0. */
void func_01EF0764(Type1 *history) {
    libc_memset(history, 0, 0x2020);
    history->f2020 = 0;
}
