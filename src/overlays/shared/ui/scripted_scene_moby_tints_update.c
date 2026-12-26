#include "common.h"
#include "names/level_04.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void scripted_scene_moby_pulse_color(s32, s32, s32, s32);
extern void exhaust_flames_set_enabled(s32);
typedef struct SceneMobyTable {
    u8 pad0[0x70];
    s32 f70;
    s32 f74;
    u8 pad78[0xC];
    s16 moby_count;
    u8 pad86[0x16A];
    u8 *mobys[0];
} SceneMobyTable;
extern SceneMobyTable D_23C100[];
extern s32 current_level;
extern u8 *hero_list_short[];

/* Per-frame pass over the slot table at D_23C100+0x1F0: sets flags on each slot by its kind, then clears the `hero_list_short` list. */
void scripted_scene_moby_tints_update(void) {
    u8 *o;
    s32 i;

    for (i = 0; i < D_23C100[0].moby_count; i++) {
        o = D_23C100[0].mobys[i];
        if (o != 0) {
            s32 k = *(s16 *)(o + 0xBC);
            if (k == 0x216A || k == 0x2691 || (k == 0x2429 && current_level == 0x2574) || k == 0x20FD || k == 0x2703 || k == 0x2505) {
                scripted_scene_moby_pulse_color(i, 0x96, 0, 0);
            }
            if (*(s16 *)(o + 0xBC) == 0x216A || *(s16 *)(o + 0xBC) == 0x2691) {
                *(u16 *)(D_23C100[0].mobys[i] + 0x74) |= 0x1000;
            }
            if (*(s16 *)(o + 0xBC) == 0xA) {
                u8 *a = D_23C100[0].mobys[i];
                if (D_23C100[0].f70 == 2) {
                    *(u16 *)(a + 0x74) |= 0x1000;
                } else {
                    *(u16 *)(a + 0x74) |= 0x1002;
                }
                scripted_scene_moby_pulse_color(i, 0x6E, 0x80306629, 0x8058B856);
            }
            if (*(s16 *)(o + 0xBC) == 0x243D) {
                scripted_scene_moby_pulse_color(i, 0x168, 0xC0808080, 0x80505050);
            }
            if (*(s16 *)(o + 0xBC) == 0x247F || *(s16 *)(o + 0xBC) == 0x24D9 || *(s16 *)(o + 0xBC) == 0x24D5) {
                scripted_scene_moby_pulse_color(i, 0x5A, 0xFFC0C0C0, 0xB0505050);
            }
        }
    }
    if (D_23C100[0].f70 == 0 && D_23C100[0].f74 < 0xA0) {
        exhaust_flames_set_enabled(0);
    }
    if (D_23C100[0].f70 == 1 && D_23C100[0].f74 >= 0x65) {
        exhaust_flames_set_enabled(0);
    }
    exhaust_flames_set_enabled(0);
    {
        s32 j;
        u8 **slot = hero_list_short;
        u8 *v = *slot;
        for (j = 0; j < 10; j++) {
            if (v != 0) {
                (*(u8 **)(v + 0x2EF0))[0x31] = 0;
            }
            slot++;
            v = *slot;
        }
    }
}
