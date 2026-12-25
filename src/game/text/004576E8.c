#include "common.h"
#include "names/resident_data.h"

extern void func_00454350(s32);
extern void func_00455E78(f32, f32, void *, s32, void *, s32, u64);
extern s32 font_current;
/* Calls func_00455E78 at scale 1 with font 0 selected, then restores the previous font. */
void func_004576E8(void *a, s32 b, void *c, s32 d)
{
    s32 previous_font = font_current;
    func_00454350(0);
    func_00455E78(1.0f, 1.0f, a, b, c, d, 0x80000000ULL);
    func_00454350(previous_font);
}
