#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

extern void *func_00595D00(void *);
extern void *func_006658C0();
extern s32 func_L00_005F1208(u128, s32);
extern void *func_L00_005F2FB8(void);
extern s32 *hero_count_ptr;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;

/* Returns 1 when every player, and probably every bot in play, is inside the volume with this
   id; 0 for id -1. */
s32 volume_contains_all_players(s32 volume_id) {
    s32 i;
    u8 *obj;
    u8 *ent;
    u8 *p;
    s32 j;

    s32 ret;

    if (volume_id == -1) { ret = 0; goto end; }
    for (i = 0; i < *hero_count_ptr; i++) {
        ent = func_006658C0(i);
        if (ent != 0 && func_L00_005F1208(*(u128 *)(ent + 0xA0), volume_id) == 0) { ret = 0; goto end; }
    }
    if (multiplayer_match_mode == 1) goto ok;
    if (multiplayer_match_mode == 0 && coop_campaign_active == 1) goto ok;
    obj = func_L00_005F2FB8();
    p = obj + 0x1D0;
    for (j = 0; j < *(s32 *)(obj + 8); j++, p += 4) {
        if (*(void **)p == 0) continue;
        if (obj[0] == 0) continue;
        if (obj[3] == 0) continue;
        if (func_00595D00(*(void **)p) == 0) continue;
        if (*(s32 *)((u8 *)func_00595D00(*(void **)p) + 4) & 0x100) continue;
        if (!((p[0x10] ^ 1) & 1)) continue;
        if (func_L00_005F1208(*(u128 *)(*(u8 **)p + 0x10), volume_id) == 0) { ret = 0; goto end; }
    }
ok:
    ret = 1;
end:
    return ret;
}
