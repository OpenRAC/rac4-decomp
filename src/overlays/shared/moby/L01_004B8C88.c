#include "common.h"

extern int func_005B4F70(void *, int);
extern void func_L01_00591BD8(void *, int, int);
/* On event 4, calls func_005B4F70 on the moby and sets state 8 when the pvar byte at 0x60D is
   set, else state 26. Returns 1. */
int func_L01_004B8C88(void *moby, int event) {
    unsigned char *pvars = *(unsigned char **)((char *)moby + 0xAC);
    if (event == 4) {
        func_005B4F70(moby, 2);
        if (pvars[0x60D] != 0) func_L01_00591BD8(moby, 8, -1);
        else func_L01_00591BD8(moby, 0x1A, -1);
    }
    return 1;
}
