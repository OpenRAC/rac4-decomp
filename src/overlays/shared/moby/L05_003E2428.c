/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"

extern f32 func_00568DE0(f32);

/* Sets the moby's +0xF4 rotation angle to func_00568DE0 of the progress value times the factor
   at +8 of its private data. */
void func_L05_003E2428(void *moby) {
    void *vars;
    vars = *(void **)((u8 *)moby + 0xAC);
    *(f32 *)((u8 *)moby + 0xF4) = (f32)(
        func_00568DE0(*(f32 *)((u8 *)vars + 4)) *
        *(f32 *)((u8 *)vars + 8)
    );
}
