#include "common.h"

void *func_L00_006A1198(s32);

/* Returns 512 times the scale of the element whose id is the argument ORed with the widget's id
   base. */
s32 func_L00_00714E68(void *label, s32 element_id) {
    return (s32) ((*(f32 *)((s8 *)(func_L00_006A1198(element_id | (*(s32 *)((s8 *)(label) + (0x10))))) + (0x1C))) * 512.0f);
}
