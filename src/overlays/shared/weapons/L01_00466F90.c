#include "common.h"
#include "names/level_01.h"

typedef unsigned int u128 __attribute__((mode(TI)));
void func_L01_00466BF8(void *, void *, u128);
void func_L01_00466838(void);
void func_L00_005B0038(void *, void (*)(void), void *);
extern s32 draw_callbacks;
/* Updates the beam's ribbons toward the given position and queues the beam's draw callback for
   this frame. */
void func_L01_00466F90(void *moby, u128 position) {
    void *vars;
    vars = *(void **)((u8 *)moby + 0xAC);
    func_L01_00466BF8(moby, (u8 *)vars + 0x60, position);
    func_L00_005B0038(&draw_callbacks, func_L01_00466838, moby);
}
