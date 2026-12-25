#include "common.h"
#include "names/level_00.h"

s32 func_L00_005BCBF0(void *, void *, s32);
extern s32 D_003DB030_[];
extern s32 D_1DFD70_[];
#define D_003DB030 (D_003DB030_[0])
#define D_1DFD70 (D_1DFD70_[0])

/* Copies the eight profile records (0xF00 bytes) into their saved copy. */
void func_L00_00751B48(void) {
    func_L00_005BCBF0(&D_1DFD70, &mp_profile_records, 0xF00);
}
