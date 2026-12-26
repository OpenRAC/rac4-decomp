#include "common.h"
#include "names/levels.h"

extern void cyclic_curve_sample(s32, s32, void *);
extern void func_L00_00695F70(void);
extern void func_L00_00695F60(void);

// Forward both arguments plus a pointer 0x10 bytes into func_L00_00695F60.
void cyclic_curve_sample_table(s32 arg0, s32 arg1) {
    cyclic_curve_sample(arg0, arg1, (u8 *)func_L00_00695F70);
}
