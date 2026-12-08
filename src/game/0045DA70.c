#include "common.h"

typedef struct { u16 f0, f2; u32 f4, f8; } Ent;
extern Ent D_001F1400[];
extern s32 func_0045DAC0(s16, s16, u32, s32);

/* Pass an unused entry to the timed lookup. */
s32 func_0045DA70(s16 a, s16 b, u32 delay, s32 c)
{
    if (D_001F1400[b].f0 == 0) {
        return func_0045DAC0(a, b, delay, c);
    }
    return 0;
}
