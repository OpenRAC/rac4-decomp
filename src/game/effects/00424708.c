#include "common.h"

extern void func_004255C0(void *);
extern void func_00424600(void *, float);
/* Works out a blend amount that falls from 1 as the word at pvars +0x54 goes from 90 to 100,
   then draws the glow with it. */
void func_00424708(char *moby)
{
    char *vars = *(char **)(moby + 0xAC);
    float strength = 1.0f - (float)(*(int *)(vars + 0x54) - 90) / 10.0f;
    func_004255C0(moby);
    func_00424600(moby, strength);
}
