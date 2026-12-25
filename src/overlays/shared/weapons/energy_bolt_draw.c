#include "common.h"
#include "names/levels.h"
s32 func_L01_00405520(void *, s32, s32, void *, f32); /* extern */

void energy_bolt_draw(void *moby) {
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    func_L01_00405520(moby + 0x10, (*(s32 *)((u8 *)(vars) + 0x40)), (*(s32 *)((u8 *)(vars) + 0x44)), moby, (*(f32 *)((u8 *)(moby) + 0x70)) * 90.0f);
}
