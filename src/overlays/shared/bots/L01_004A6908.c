#include "common.h"

extern void func_L01_004A3208(void *, unsigned char, int, int);
extern void func_L01_005AF340(void *);

/* Puts the bot back into working order: full health and its class's collision, and two parts (1
   and 2) are set up again. */
void func_L01_004A6908(char *moby) {
    char *vars = *(char **)(moby + 0xAC);
    func_L01_005AF340(moby);
    *(int *)(vars + 0x290) = 0;
    *(float *)(vars + 0x50) = (float)*(int *)(vars + 0x54);
    *(int *)(moby + 0x98) = *(int *)(*(char **)(moby + 0x24) + 0x10);
    func_L01_004A3208(moby, 1, 0, 0);
    func_L01_004A3208(moby, 2, 0, 0);
}
