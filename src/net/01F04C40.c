/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    u32 a[10];
    u32 countA;
    u32 b[10];
    u32 countB;
} NetBuf01F04C40;

void func_01F04C40(NetBuf01F04C40 *p)
{
    s32 i;
    for (i = 0; i < 10; i++) {
        p->a[i] = 0;
        p->b[i] = 0;
    }
    p->countA = 0;
    p->countB = 0;
}
