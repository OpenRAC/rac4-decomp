#include "common.h"

extern void func_L00_005F1520(int);
extern void func_L01_00468F58(void *);

/* Forgets the current attack, resets the moby and starts a new attack. */
void func_L01_00469250(void *moby) {
    void *vars = *(void **)((char *)moby + 0xAC);

    *(short *)((char *)vars + 0x4FE) = -1;
    func_L00_005F1520((int)moby);
    func_L01_00468F58(moby);
}
