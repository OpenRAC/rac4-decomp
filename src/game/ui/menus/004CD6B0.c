#include "common.h"

typedef struct PartMoby {
    char pad[0x74];
    u16 f74;
} PartMoby;

/* Place the selected bit in the appropriate object. */
void func_004CD6B0(PartMoby *first, PartMoby *second, u32 bit)
{
    if (bit < 5 || !second) {
        first->f74 = 1 << bit;
        if (second)
            second->f74 = 0;
    } else {
        bit -= 5;
        if (bit < 3) {
            first->f74 = 0;
            second->f74 = 1 << bit;
        }
    }
}
