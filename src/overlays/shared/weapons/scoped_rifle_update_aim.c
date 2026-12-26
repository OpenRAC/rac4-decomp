/* cflags: -fno-thread-jumps */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"
/* No donor. Reconstructed from the retail object-effect callback and its two draw sites. */
#define FIELD(o,t,n) (*(t)((u8 *)(o)+(n)))
extern s32 D_0038EB24[],D_0024AEF0[],*hero_count_ptr; extern void *D_00222AA4[];
extern void scoped_rifle_draw_scope_overlay(void *);
extern void callback_list_append(void *,void (*)(void *),void *);
extern s32 hero_current_weapon_has_ammo(void *);
extern void target_marker_add(s32, void *, u32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
/* Per frame while the hero aims the scoped rifle: hides the weapon for a player seen through the
   scope and queues the scope overlay, records a fully locked target in the pvars and draws the
   reticle over it. */
void scoped_rifle_update_aim(void *moby, void *hero) {
    s32 tick;
    s32 mode;
    void *pvars;

    pvars = FIELD(moby, void **, 0xAC);
    if (FIELD(hero, u8 *, 0x266D) != 0) {
        FIELD(moby, s8 *, 0x31) = 0;
        FIELD(moby, u16 *, 0x34) = (u16) (FIELD(moby, u16 *, 0x34) | 1);
    }
    if ((FIELD(hero, u8 *, 0x266D) != 0) && (D_0038EB24[0] == 0)) {
        void (*draw_overlay)(void *)=scoped_rifle_draw_scope_overlay;
        callback_list_append(D_00222AA4,draw_overlay,moby);
        mode = *hero_count_ptr;
        if (mode == 1) {
            D_0024AEF0[0] = mode;
        }
    }
    if ((FIELD(hero, u8 *, 0x2660) == 0) && (FIELD(hero, f32 *, 0x1A20) >= 1.0f)) {
        FIELD(pvars, u8 *, 0x2C) = 1U;
        FIELD(pvars, s32 *, 0x30) = (s32) FIELD(hero, s32 *, 0x19FC);
    } else {
        FIELD(pvars, u8 *, 0x2C) = 0U;
        FIELD(pvars, s32 *, 0x30) = 0;
    }
    if (!FIELD(hero, s32 *, 0x2E10) && FIELD(pvars, u8 *, 0x2C)) {
        tick = FIELD(pvars, u16 *, 0x2E) + 1;
        FIELD(pvars, u16 *, 0x2E) = (u16) tick;
        if ((s16)tick >= 0x1F) {
            FIELD(pvars, u16 *, 0x2E) = 0U;
        }
        if ((FIELD(pvars, f32 *, 4) <= 0.0f) && (hero_current_weapon_has_ammo(hero) != 0) && ((s16) FIELD(pvars, u16 *, 0x2E) >= 6) && (FIELD(hero, u8 *, 0x266D) != 0)) {
            target_marker_add(FIELD(FIELD(hero, void **, 0x14), s32 (**)(void *), 0x4C)(hero), moby, 0x200000FF, 0, 3, -1, 4, 0.8f, 0.0f, 90.f, 0.5f, 0.5f, 40.f, 40.f);
        }
    } else if (FIELD(hero, u8 *, 0x266D) != 0) {
            target_marker_add(FIELD(FIELD(hero, void **, 0x14), s32 (**)(void *), 0x4C)(hero), moby, 0xA0FFFFFF, 0, 3, -1, 4, 0.8f, 0.0f, 90.f, 0.5f, 0.5f, 40.f, 40.f);
        }
}
