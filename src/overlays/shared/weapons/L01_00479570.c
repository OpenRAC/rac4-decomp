#include "common.h"

typedef unsigned int Quadword __attribute__((mode(TI)));
extern void *func_L01_00479178(u8 *object, Quadword unused, Quadword position);

/* Calls func_L01_00479178 with the quadword at +0xC0 of the object (its first axis) and the
   given position, and returns its result. */
void *func_L01_00479570(u8 *moby, const Quadword *position)
{
    return func_L01_00479178(moby, *(const Quadword *)(moby + 0xC0), *position);
}
