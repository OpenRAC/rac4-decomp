/* cflags: @ee296 -O2 -G0 -fno-schedule-insns */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
} Pair;

typedef struct {
    char *f0;
    Pair *f4;
} Holder;

extern char D_003CD3E8[];

void func_0040B688__pal(Holder *holder, Pair *pair)
{
    holder->f4 = pair;
    pair->f4 = 0;
    pair->f0 = 0;
    holder->f0 = D_003CD3E8;
}
