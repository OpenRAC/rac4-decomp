#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E60A0(s32);
extern u8 *moby_spawn_attached_child(void *arg0, s32 arg1);

// Activate the object's first and/or second linked ids, randomly when both are flagged.
void target_moby_spawn_attachments(void *arg0) {
    u8 *s = *(u8 **)((u8 *)arg0 + 0xAC);
    if (s[0x1C0] != 0) {
        if (s[0x1C1] != 0) {
            switch (func_L00_005E60A0(3)) {
            case 0:
                moby_spawn_attached_child(arg0, *(s32 *)(s + 0x1B8));
                break;
            case 1:
                moby_spawn_attached_child(arg0, *(s32 *)(s + 0x1B8));
                moby_spawn_attached_child(arg0, *(s32 *)(s + 0x1BC));
                break;
            case 2:
                moby_spawn_attached_child(arg0, *(s32 *)(s + 0x1BC));
                break;
            }
        } else {
            moby_spawn_attached_child(arg0, *(s32 *)(s + 0x1B8));
        }
    } else if (s[0x1C1] != 0) {
        moby_spawn_attached_child(arg0, *(s32 *)(s + 0x1BC));
    }
}
