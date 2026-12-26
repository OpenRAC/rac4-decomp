#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E6560(u8 *);
extern s32 u32_list_contains(s32, s32, u8 *);

/* Returns 1 if a moby must not be added to the target list: it fails the validity test, is
   already listed, has a class type other than 5, 9 or 13, or has 0x2073 at +0xBC. */
s32 beam_weapon_is_target_excluded(u8 *target, s32 list, s32 count) {
    u8 class_type;

    if (func_L00_005E6560(target) != 0) {
        return 1;
    }
    if (u32_list_contains(list, count, target) != 0) {
        return 1;
    }
    class_type = *(u8 *)(*(u8 **)(target + 0x24) + 0x46);
    return (class_type != 5 && class_type != 9 && class_type != 0xD) || *(s16 *)(target + 0xBC) == 0x2073;
}
