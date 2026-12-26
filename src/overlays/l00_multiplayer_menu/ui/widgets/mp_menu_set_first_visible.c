#include "common.h"
#include "names/levels.h"

typedef struct { unsigned char pad0[0x5C]; s32 row_count; unsigned char pad60[0xC0]; s32 item_count; unsigned char pad124[0x400]; s32 f524; s32 f528; s32 first_visible; } TypeClamp;

// Set the +0x52C position from value: -1 gives 0, -2 gives the maximum (+0x120
// minus +0x5C), other negatives keep it and a value below +0x120 is taken as
// is. The result is then clamped to 0..maximum.
void mp_menu_set_first_visible(TypeClamp *obj, s32 value) {
    if (value == -1) obj->first_visible = 0;
    else if (value == -2) obj->first_visible = obj->item_count - obj->row_count;
    else if (value < 0) { }
    else if (value < obj->item_count) obj->first_visible = value;
    if (obj->item_count - obj->row_count < obj->first_visible) obj->first_visible = obj->item_count - obj->row_count;
    if (obj->first_visible < 0) obj->first_visible = 0;
}
