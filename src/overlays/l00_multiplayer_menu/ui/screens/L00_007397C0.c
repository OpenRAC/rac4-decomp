#include "common.h"

// While +0x260 is set: call func_L00_007647B0(0xBC) and the three updates, then clear it.

typedef struct Type1 {
    char _p0[0x260];
    u8 f260;
} Type1;

extern void func_L00_007647B0(s32 arg0);
extern void func_L00_0071B478(Type1 *arg0);
extern void func_L00_0071BC68(Type1 *arg0);
extern void func_L00_0071BB58(Type1 *arg0);

/* While the flag at +0x260 is set, plays sound 0xBC, runs the three page release routines and
   clears the flag. */
void func_L00_007397C0(Type1 *menu) {
    if (menu->f260 != 0) {
        func_L00_007647B0(0xBC);
        func_L00_0071B478(menu);
        func_L00_0071BC68(menu);
        func_L00_0071BB58(menu);
        menu->f260 = 0;
    }
}
