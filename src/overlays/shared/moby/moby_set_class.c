#include "common.h"
#include "names/levels.h"

extern u8 D_0024A110[];
extern s32 D_002495C0[];

/* Gives a moby another class: stores the class id, looks up its class index byte and stores the
   class pointer. From rac3-decomp's func_L40_004224A0, constants adapted. */
void moby_set_class(u8 *moby, s32 class_id) {
    u8 class_index;
    *(s16 *)(moby + 188) = class_id;
    class_index = D_0024A110[(s16)class_id];
    moby[34] = class_index;
    *(s32 *)(moby + 36) = D_002495C0[moby[34]];
}
