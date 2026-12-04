/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct Type1 Type1;
typedef Type1 *(*Type2)(void);

extern void *func_00517808(void);
extern s32 func_L00_00537F68(void *);
extern Type2 func_L00_0053A418(s32, s32);

struct Type1 {
    u8 f0[0x18];
    s32 (*f18)(Type1 **, void *, s32, s32, s32);
};

/* Selects a replacement dispatch table when requested, then calls its method. */
s32 func_L00_00538B68(Type1 **a0, void *a1, s32 a2, s32 a3, s32 a4)
{
    Type2 fallback = *(Type2 *)((u8 *)func_00517808() + 0xC);
    Type1 *table = *a0;

    if (a2 == 1 && table != 0 && !(a3 & 1)) {
        Type2 select = func_L00_0053A418(func_L00_00537F68(a1), 2);

        Type1 *replacement;

        if (select != 0) {
            table = replacement = select();
        } else {
            table = replacement = fallback();
        }
        *a0 = replacement;
    }

    return table->f18(a0, a1, a2, a3, a4);
}
