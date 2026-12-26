#include "common.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x70];
    s32 x70;
    s32 x74;
    u8 pad78[0xC];
    s16 n;
    u8 pad86[0x16A];
    u8 *mobys[1];
} Arena;

extern Arena scripted_scene_l05;
#include "pal/l05_00363038.h"
extern s32 current_level;
extern void scripted_scene_moby_pulse_color(s32, s32, s32, s32);
extern void exhaust_flames_set_enabled(s32);
extern void func_L02_004E5148(void);

/* Sets the level's mobys up by class: registers color effects and part masks for certain
   classes, then clears a byte in each hero's block at +0x2EF0. */
void dark_cathedral_setup_mobys(void) {
    u8 *moby;
    u8 *other;
    u8 *hero;
    s32 i;
    s32 j;
    s32 class_id;

    for (i = 0; i < scripted_scene_l05.n; i++) {
        moby = scripted_scene_l05.mobys[i];
        if (moby != NULL) {
            class_id = *(s16 *)(moby + 0xBC);
            if (class_id == 0x216A || class_id == 0x2691 || (class_id == 0x2429 && current_level == 0x2574) || class_id == 0x20FD || class_id == 0x2703 || class_id == 0x2505) {
                scripted_scene_moby_pulse_color(i, 0x7D, 0, 0);
            }
            if (*(s16 *)(moby + 0xBC) == 0x216A || *(s16 *)(moby + 0xBC) == 0x2691) {
                *(u16 *)(scripted_scene_l05.mobys[i] + 0x74) |= 0x1000;
            }
            if (*(s16 *)(moby + 0xBC) == 0xA) {
                other = scripted_scene_l05.mobys[i];
                if (scripted_scene_l05.x70 == 2) {
                    *(u16 *)(other + 0x74) |= 0x1000;
                } else {
                    *(u16 *)(other + 0x74) |= 0x1002;
                }
                scripted_scene_moby_pulse_color(i, 0x5C, 0x80306629, 0x8058B856);
            }
            if (*(s16 *)(moby + 0xBC) == 0x243D) {
                scripted_scene_moby_pulse_color(i, 0x12C, 0xC0808080, 0x80505050);
            }
            if (*(s16 *)(moby + 0xBC) == 0x247F || *(s16 *)(moby + 0xBC) == 0x24D9 || *(s16 *)(moby + 0xBC) == 0x24D5) {
                scripted_scene_moby_pulse_color(i, 0x4B, 0xFFC0C0C0, 0xB0505050);
            }
        }
    }
    func_L02_004E5148();
    if (scripted_scene_l05.x70 == 2 && scripted_scene_l05.x74 < 0xA0) {
        exhaust_flames_set_enabled(0);
    }
    if (scripted_scene_l05.x70 == 3 && scripted_scene_l05.x74 >= 0x65) {
        exhaust_flames_set_enabled(0);
    }
    exhaust_flames_set_enabled(0);
    for (j = 0, hero = hero_list[0]; j < 10; hero = hero_list[++j]) {
        if (hero != NULL) {
            (*(u8 **)(hero + 0x2EF0))[0x31] = 0;
        }
    }
}
