#include "common.h"
#include "names/pal/levels.h"
/* Both native float paths, with the live input updated in the negative path. */
f32 fraction_part(f32 value)
{
    if(value<0.0f){
        value=-value;
        return 1.0f-(value-=(f32)(s32)value);
    }
    return value-(f32)(s32)value;
}
