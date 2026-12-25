#include "common.h"
typedef struct { s32 a; s16 b; s16 c; s32 d; s16 e; } S;
/* Sets a query's expiry frame, number of steps and tag. Returns 1. */
s32 func_L01_00572B08(S *query, u16 tag, s32 expiry, u16 steps)
{
    if (query == 0) {
        return 1;
    }
    query->a = expiry;
    query->c = steps;
    query->e = tag;
    return 1;
}
