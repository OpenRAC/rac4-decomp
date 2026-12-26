#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct HitRecord {
    u8 pad0[0x3C];
    u8 *moby;
} HitRecord;

extern HitRecord hit_records[];
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 current_mission;
extern s32 D_00222B20[2];
extern s32 D_00222B50[2];
extern void moby_delete(void *);
extern void moby_set_state(u8 *, s32, s32);
extern u8 *moby_damage_get(u8 *, s32, s32);
extern void moby_get_bangle_mask(u8 *, s32 *, s32 *);
extern f32 rand_range(f32, f32);
extern u128 moby_local_to_world(u8 *, u128, f32, f32, f32);
extern void effect_spawn_impact_burst(void *, u128, u128, f32, s32, s32, s32, s32);
extern void moby_break_into_pieces(u8 *, s32, u128, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void breakable_drop_bolts(u8 *);
extern void *moby_spawn_copy(void *, s32, s32);
extern s32 sound_play_moby(s32, s32, u8 *);

/* Runs a light fixture: waits to be lit, then bursts with a flash and a sound and removes itself; pos is read before it is set, as on the disc. */
void light_fixture_update(u8 *moby) {
    u128 pos[1];
    /* FAKEMATCH: the 0 is never read. A first use in front of the switch makes cse keep at as a copy of its own beside pos[0]. */
    u128 at = 0;
    u8 *r;
    s32 a;
    s32 b;
    f32 size;

    if (multiplayer_match_mode == 0 && coop_campaign_active == 1 && current_mission < 8) {
        moby_delete(moby);
        return;
    }
    switch (moby[0x20]) {
    case 0:
        moby[0x2C] = 0xFF;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
            r = 0;
        } else {
            r = moby_damage_get(moby, 0x0FFFFFFF, 0);
        }
        if (r != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        size = 1.0f;
        moby_get_bangle_mask(moby, &a, &b);
        pos[0] = moby_local_to_world(moby, pos[0], *(f32 *)(moby + 0x70) * 0.0f, *(f32 *)(moby + 0x70) * -5.5f, *(f32 *)(moby + 0x70) * 6.75f);
        at = pos[0];
        effect_spawn_impact_burst(D_00222B20, at, *(u128 *)(moby + 0xE0), rand_range(size, 4.0f), 0x7F808080, 0x808080, 1, 1);
        moby_break_into_pieces(moby, a, *(u128 *)D_00222B50, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, size, size, 0x23, 0, 3, 0, 0);
        breakable_drop_bolts(moby);
        moby_spawn_copy(moby, 0x2464, 0);
        sound_play_moby(0, 0, moby);
        moby_delete(moby);
        break;
    }
}
