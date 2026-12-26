#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x70];
    s32 x70;
    s32 time;
    u8 pad78[0xC];
    s16 moby_count;
    u8 pad86[0x16A];
    u8 *mobys[1];
} ScriptedScene;

extern ScriptedScene scripted_scene;
extern u8 *hero_list[];
extern s32 current_level;
extern void scripted_scene_moby_pulse_color(s32, s32, s32, s32);
extern void exhaust_flames_set_enabled(s32);
extern void scripted_scene_mode_effects_l02(void);

/* Goes over the scripted scene's mobys and, by class, gives them a pulsing color or sets drawing
   flags, then runs the scene's mode step and clears a byte on each player's moby. */
void scripted_scene_style_mobys(void) {
    u8 *moby;
    u8 *m;
    u8 *q;
    s32 i;
    s32 j;
    s32 class_id;

    for (i = 0; i < scripted_scene.moby_count; i++) {
        moby = scripted_scene.mobys[i];
        if (moby != NULL) {
            class_id = *(s16 *)(moby + 0xBC);
            if (class_id == 0x216A || class_id == 0x2691 || (class_id == 0x2429 && current_level == 0x2574) || class_id == 0x20FD || class_id == 0x2703 || class_id == 0x2505) {
                scripted_scene_moby_pulse_color(i, 0x96, 0, 0);
            }
            if (*(s16 *)(moby + 0xBC) == 0x216A || *(s16 *)(moby + 0xBC) == 0x2691) {
                *(u16 *)(scripted_scene.mobys[i] + 0x74) |= 0x1000;
            }
            if (*(s16 *)(moby + 0xBC) == 0xA) {
                m = scripted_scene.mobys[i];
                if (scripted_scene.x70 == 2) {
                    *(u16 *)(m + 0x74) |= 0x1000;
                } else {
                    *(u16 *)(m + 0x74) |= 0x1002;
                }
                scripted_scene_moby_pulse_color(i, 0x6E, 0x80306629, 0x8058B856);
            }
            if (*(s16 *)(moby + 0xBC) == 0x243D) {
                scripted_scene_moby_pulse_color(i, 0x168, 0xC0808080, 0x80505050);
            }
            if (*(s16 *)(moby + 0xBC) == 0x247F || *(s16 *)(moby + 0xBC) == 0x24D9 || *(s16 *)(moby + 0xBC) == 0x24D5) {
                scripted_scene_moby_pulse_color(i, 0x5A, 0xFFC0C0C0, 0xB0505050);
            }
        }
    }
    scripted_scene_mode_effects_l02();
    if (scripted_scene.x70 == 0x1 && scripted_scene.time < 0xA0) {
        exhaust_flames_set_enabled(0);
    }
    if (scripted_scene.x70 == 0x2 && scripted_scene.time >= 0x65) {
        exhaust_flames_set_enabled(0);
    }
    exhaust_flames_set_enabled(0);
    for (j = 0, q = hero_list[0]; j < 10; q = hero_list[++j]) {
        if (q != NULL) {
            (*(u8 **)(q + 0x2EF0))[0x31] = 0;
        }
    }
}
