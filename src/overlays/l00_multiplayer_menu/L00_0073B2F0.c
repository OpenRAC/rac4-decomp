#include "common.h"

/* C flags are the file defaults. */
extern s32 func_L00_00709318(s32 arg0, s32 arg1, s32 arg2);
extern void func_L00_00709378(s32 arg0, s32 arg1);
extern s32 func_L00_0073D928[];
extern s32 func_L00_0073D9E8[];
extern s32 D_00223400;
extern s32 D_00223404;

/* Register the two player tables, then hand each of the two slots both tables. */
void func_L00_0073B2F0(void) {
    s32 i;

    i = 0;
    D_00223400 = func_L00_00709318((s32)func_L00_0073D928, 0, 0);
    D_00223404 = func_L00_00709318((s32)func_L00_0073D9E8, 0, 0);
    do {
        func_L00_00709378(D_00223400, i);
        func_L00_00709378(D_00223404, i);
        i++;
    } while (i < 2);
}
