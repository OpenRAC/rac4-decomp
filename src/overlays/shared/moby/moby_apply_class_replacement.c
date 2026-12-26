#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005C8CF0(s16);
extern void *func_L00_005DEBD0(s32, s32, s32);
extern void moby_change_class_level(void *, s32, s32);

typedef s32 (*Fn0)();

/* Unless the hook of class 0x20A3 returns non-zero, looks up the replacement class of the moby
   and, if it differs, applies it with `moby_change_class_level`. */
void moby_apply_class_replacement(u8 *moby) {
    void **hook;
    s32 new_class;

    hook = func_L00_005DEBD0(0x20A3, 0x10, 0x1C);
    if (hook != 0 && hook[5] != 0 && ((Fn0)hook[5])() != 0) {
        return;
    }
    new_class = func_L00_005C8CF0(*(s16 *)(moby + 0xBC));
    if (new_class != *(s16 *)(moby + 0xBC)) {
        moby_change_class_level(moby, new_class, new_class);
    }
}
