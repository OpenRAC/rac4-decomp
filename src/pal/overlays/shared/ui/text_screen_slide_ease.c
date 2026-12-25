#include "common.h"
#include "names/pal/levels.h"
/* Returns a*t + (b - a)*t*t as an integer: a curve from 0 at t = 0 to b at t = 1, used to slide
   text lines. */
s32 text_screen_slide_ease(f32 first,f32 second,f32 weight)
{
    return (s32)((first*weight)+((second-first)*(weight*weight)));
}
