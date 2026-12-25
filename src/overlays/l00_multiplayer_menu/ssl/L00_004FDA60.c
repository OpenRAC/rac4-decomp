/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C1C60 */

extern void *crypto_malloc(s32);
extern void libc_memset(void *, s32, s32);
extern void func_L00_004FDB38(void *);

typedef struct {
    u8 pad00[0x30];
    void *f30;
    void *f34;
} Type1;

typedef struct {
    u8 pad00[0x50];
    Type1 *f50;
} Type2;

/* Allocate and initialize the connection state. */
s32 func_L00_004FDA60(Type2 *arg0) {
    Type1 *state = crypto_malloc(0x130);
    if (state != 0) {
        libc_memset(state, 0, 0x130);
        state->f30 = 0;
        state->f34 = 0;
        arg0->f50 = state;
        func_L00_004FDB38(arg0);
        return 1;
    }
    return 0;
}
