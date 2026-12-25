/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern void func_004FAD28(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(s32);

typedef struct {
    u8 pad0[0xC];
    void (*fC)(void *);
    u8 pad10[0x28];
    s32 f38;
    void (*f3C)(void *, s32);
    s32 f40;
} Type1;

typedef struct {
    Type1 *f0;
    u8 pad4[4];
    s32 f8;
    void *fC;
} Type2;

/* Reuse or allocate the buffer for the selected record, then invoke its callbacks. */
s32 func_L00_00519490(Type2 *arg0, Type1 *arg1)
{
    if (arg1 == 0) {
        arg1 = arg0->f0;
    } else {
        arg0->f0 = arg1;
    }

    if (arg1 == 0) {
        ERR_put_error(6, 0x71, 0x75, 0, 0);
        return 0;
    }

    if (arg0->fC == 0 || arg0->f8 < arg1->f38) {
        if (arg0->fC != 0) {
            func_004FAD28(arg0->fC);
        }

        arg0->fC = crypto_malloc(arg1->f38);
        if (arg0->fC == 0) {
            ERR_put_error(6, 0x71, 0x21, 0, 0);
            return 0;
        }

        libc_memset(arg0->fC, 0, arg1->f38);
    }
    arg0->f8 = arg1->f38;

    if (arg1->f3C != 0) {
        arg1->f3C(arg0->fC, arg1->f40);
    }
    arg1->fC(arg0->fC);
    return 1;
}
