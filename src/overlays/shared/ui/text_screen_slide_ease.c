#include "common.h"
#include "names/levels.h"

/* from rac3-decomp's func_L01_00400368 */
s32 text_screen_slide_ease(f32 start,f32 end,f32 t) {
 f32 difference=end-start;
 f32 squared=t*t;
 start=start*t;
 difference=difference*squared;
 start=start+difference;
 return (s32)start;
}
