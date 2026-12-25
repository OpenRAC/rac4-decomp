/* cflags: @ee29 -O2 -G8 */
#include "common.h"
typedef struct P { char _p0[0x10]; s32 f10; } P;
typedef struct O { char _p0[0x20]; u8 f20; char _p21[3]; P *f24; char _p28[0x98 - 0x28]; s32 f98; char _p9C[0xBC - 0x9C]; s16 fBC; } O;
O *D_00221980;
/* When D_00221980 holds a live moby of class 0x2748, restores the pointer at +0x98 from its
   class data (probably collision) if enable is set, and clears it otherwise. */
void func_L01_00474DC8(s32 enable) {
    O *moby = D_00221980;
    if (moby != NULL && moby->f20 != 0xFE && moby->f20 != 0xFD && moby->fBC == 0x2748) {
        if (enable != 0) {
            moby->f98 = moby->f24->f10;
        } else {
            moby->f98 = 0;
        }
    }
}
