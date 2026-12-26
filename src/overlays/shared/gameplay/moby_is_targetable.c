#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005F13D8(void);
extern void *func_L00_006A99B0(void *);
extern s32 func_L00_006F5030(void *, s32);
extern s32 is_multiplayer;

/* Returns whether a moby qualifies as a target for the owner: class 0x210D always does, hidden,
   excluded, own and flagless mobys do not, and the rest depend on the class type and team. */
s32 moby_is_targetable(u8 *owner, u8 *target) {
    u8 *moby;
    u8 *source;
    u8 *hero;
    void *a;
    void *vt;
    s32 v1;
    s32 result;

    moby = target;
    source = owner;
    v1 = *(s16 *)(moby + 0xBC);
    if (v1 == 0x210D) {
        return 1;
    }
    if (moby[0x31] == 0) {
        return 0;
    }
    if (v1 == 0x19C0 || v1 == 0x1AE6 || v1 == 0x244B || v1 == 0x209A) {
        return 0;
    }
    if ((s32)moby == *(s32 *)(source + 0xBC)) {
        return 0;
    }
    if ((*(u16 *)(moby + 0x34) & 0x1000) == 0) {
        return 0;
    }
    if (*(void **)(moby + 0x24) == 0) {
        return 0;
    }
    hero = *(u8 **)(source + 0x130);
    a = func_L00_006A99B0(moby);
    if (a != 0 && is_multiplayer == 1) {
        vt = *(void **)((u8 *)a + 0x14);
        result = ((s32 (*)(void *, s32))(*(void **)((u8 *)vt + 0x1C)))(a, *(s32 *)(hero + 0x2F14));
        if (result != 0) {
            return 0;
        }
    }
    result = ((s32 (*)(void *))func_L00_005F13D8)(moby);
    if ((*(u8 **)(moby + 0x24))[0x46] == 5 || result == 0x40 ||
        ((*(u8 **)(moby + 0x24))[0x46] == 0x11 &&
         (*(s16 *)(moby + 0xBC) == 0x2077 || *(s16 *)(moby + 0xBC) == 0x253A) &&
         hero != 0 && *(s32 *)(hero + 0x2318) == 0xD)) {
        return 1;
    }
    if ((*(u8 **)(moby + 0x24))[0x46] == 0xD) {
        if (func_L00_006F5030(moby, *(s32 *)(*(u8 **)(source + 0x130) + 0x2F14)) != 0) {
            return 1;
        }
    }
    return 0;
}
