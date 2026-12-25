#include "common.h"

extern u8 D_306F2C[];
extern u8 D_3070D8[];
/* Sets the target of a box's corner pieces, applying it at once while the box is hidden. */
void func_0049C328(s32 context, s32 box_index, s32 corners_on) {
    u8 *box;
    u8 temp;

    if (context == 4) {
        box = D_306F2C + box_index * 0x34;
    } else {
        box = D_3070D8 + (context << 9) + box_index * 0x34;
    }
    temp = box[0x24];
    box[0x2C] = corners_on;
    if (temp == 0) {
        *(f32 *)(box + 0x30) = (f32)(corners_on & 0xFF);
    }
}
