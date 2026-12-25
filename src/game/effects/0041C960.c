#include "common.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

extern void func_0041C7E8(void *object, Quadword position, s32 count,
                          f32 radius, f32 speed, f32 spread);

/* Calls func_0041C7E8 once for the object with the 16 bytes at 0x40 of its private data and the
   values 1.2, 0.3 and 0.5. */
void func_0041C960(char *moby)
{
    char *vars = *(char **)(moby + 0xAC);

    func_0041C7E8(moby, *(Quadword *)(vars + 0x40), 1,
                  1.2f, 0.3f, 0.5f);
}
