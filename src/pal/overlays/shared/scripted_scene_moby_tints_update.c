#include "common.h"
#include "names/pal/level_04.h"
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

extern Arena D_0023C200;
extern u8 *hero_list[];
extern s32 current_level;
extern void scripted_scene_moby_pulse_color(s32, s32, s32, s32);
extern void exhaust_flames_set_enabled(s32);

// Goes through the mobys in the table at +0x1F0 of the block (count at +0x84). Depending on the value at each
// moby's +0xBC it calls `scripted_scene_moby_pulse_color` with fixed values and sets bits in its +0x74. Then it calls
// `exhaust_flames_set_enabled` according to +0x70 and +0x74 of the block and, for each entry of the 10-entry table, clears
// byte +0x31 of the object at the entry's +0x2EF0.
void scripted_scene_moby_tints_update(void) {
    u8 *moby;
    u8 *m;
    u8 *q;
    s32 i;
    s32 j;
    s32 id;

    for (i = 0; i < D_0023C200.n; i++) {
        moby = D_0023C200.mobys[i];
        if (moby != NULL) {
            id = *(s16 *)(moby + 0xBC);
            if (id == 0x216A || id == 0x2691 || (id == 0x2429 && current_level == 0x2574) || id == 0x20FD || id == 0x2703 || id == 0x2505) {
                scripted_scene_moby_pulse_color(i, 0x7D, 0, 0);
            }
            if (*(s16 *)(moby + 0xBC) == 0x216A || *(s16 *)(moby + 0xBC) == 0x2691) {
                *(u16 *)(D_0023C200.mobys[i] + 0x74) |= 0x1000;
            }
            if (*(s16 *)(moby + 0xBC) == 0xA) {
                m = D_0023C200.mobys[i];
                if (D_0023C200.x70 == 2) {
                    *(u16 *)(m + 0x74) |= 0x1000;
                } else {
                    *(u16 *)(m + 0x74) |= 0x1002;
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
    if (D_0023C200.x70 == 0 && D_0023C200.x74 < 0xA0) {
        exhaust_flames_set_enabled(0);
    }
    if (D_0023C200.x70 == 1 && D_0023C200.x74 >= 0x65) {
        exhaust_flames_set_enabled(0);
    }
    exhaust_flames_set_enabled(0);
    for (j = 0, q = hero_list[0]; j < 10; q = hero_list[++j]) {
        if (q != NULL) {
            (*(u8 **)(q + 0x2EF0))[0x31] = 0;
        }
    }
}
