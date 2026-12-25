#include "common.h"

extern void func_00464038(s32 arg0);
extern void func_004F3468(void);
extern u32 D_1DFC40[];

/* Starts a transition scene: loads its data, stores its header index and loads the first level
   header. */
void func_004F4F70(s32 header_index) {
    func_004F3468();
    D_1DFC40[5] = header_index;
    D_1DFC40[6] = 0;
    func_00464038(0);
}
