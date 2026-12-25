#include "common.h"
#include "names/level_00.h"

extern s32 func_005015B0(s32 arg0, s32 arg1);
s32 D_00220474 = 0;
extern s32 gui_element_type_level;
// Return 1 when type_id equals D_00220474 or `gui_element_type_level`, else the helper result masked to a byte.
s32 func_L00_006A6260(s32 object, s32 type_id) {
    s32 result;

    if (type_id != D_00220474) {
        if (gui_element_type_level == type_id) {
            result = 1;
        } else {
            result = func_005015B0(object, type_id);
        }
        return result & 0xFF;
    }
    return 1;
}
