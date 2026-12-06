/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    const char *f8;
    const char *fC;
} Type1;

extern s32 D_004A03AC[];
extern s32 func_L00_004F8BE0(void *self, s32 a1);
extern s32 func_L00_0051C080(void);

/* C adapted from rac3-decomp func_L39_004E03B8 */
/* Looks up a table entry and follows at most ten aliases. */
const char *func_L00_0051C1B8(const char *a0, s32 a1)
{
    Type1 q;
    Type1 *r;
    s32 i = 0;
    s32 flag;

    if (a0 == 0) {
        return 0;
    }
    if (D_004A03AC[0] == 0 && !func_L00_0051C080()) {
        return 0;
    }
    flag = a1 & 0x8000;
    a1 &= ~0x8000;
    q.f8 = a0;
    q.f0 = a1;
    for (;;) {
        r = (Type1 *)func_L00_004F8BE0((void *)D_004A03AC[0], (s32)&q);
        if (r == 0) {
            return 0;
        }
        if (r->f4 && !flag) {
            if (++i > 10) {
                return 0;
            }
            q.f8 = r->fC;
        } else {
            return r->fC;
        }
    }
}
