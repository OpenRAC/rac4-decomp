#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *func_00595D00(void *);
extern void *func_006658C0();
extern s32 func_L00_005E6058(void *, s32, s32);
extern void *func_L00_005F2FB8(void);
extern s32 *hero_count_ptr;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;

// Return 1 if any player or registered object (by its +0x10 record) matches arg0.
s32 area_contains_any_player(s32 arg0) {
    s32 i;
    u8 *obj;
    u8 *ent;
    u8 *p;
    s32 j;

    s32 ret;

    if (arg0 == -1) return 0;
    for (i = 0; i < *hero_count_ptr; i++) {
        ent = func_006658C0(i);
        if (ent != 0 && func_L00_005E6058(ent + 0xA0, arg0, 0) != 0) { ret = 1; goto end; }
    }
    if (multiplayer_match_mode == 1) goto fail;
    if (multiplayer_match_mode == 0 && coop_campaign_active == 1) goto fail;
    obj = func_L00_005F2FB8();
    p = obj + 0x1D0;
    for (j = 0; j < *(s32 *)(obj + 8); j++, p += 4) {
        if (*(void **)p == 0) continue;
        if (obj[0] == 0) continue;
        if (obj[3] == 0) continue;
        if (!((p[0x10] ^ 1) & 1)) continue;
        if (func_00595D00(*(void **)p) == 0) continue;
        if (*(s32 *)((u8 *)func_00595D00(*(void **)p) + 4) & 0x100) continue;
        if (func_L00_005E6058(*(u8 **)p + 0x10, arg0, 0) != 0) { ret = 1; goto end; }
    }
fail:
    ret = 0;
end:
    return ret;
}
