#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0[0x74];
    u16 flags;
    u8 f76[0x46];
    s16 classId;
} Moby;

typedef struct {
    u8 f0[0x70];
    s32 mode;
    u8 f74[0x10];
    s16 count;
    u8 f86[0x16A];
    Moby *objects[0];
} SceneMobyList;

typedef struct {
    u8 f0[0x31];
    u8 f31;
} Type3;

typedef struct {
    u8 f0[0x2EF0];
    Type3 *moby;
} Hero;

extern SceneMobyList scripted_scene;
extern Hero *hero_list[11];
extern s32 current_level;
extern void scripted_scene_moby_pulse_color(s32, s32, u32, u32);
extern void scene_update_effects_by_mode_l15(void);
extern void exhaust_flames_set_enabled(s32);

/* Sets class-specific effects and resets a state byte on each player. */
void scripted_scene_setup_mobys_l15(void) {
    Moby *object;
    s32 index;
    s32 remaining;
    Hero *player;
    Hero **slot;

    for (index = 0; index < scripted_scene.count; ++index) {
        s32 classId;

        object = scripted_scene.objects[index];
        if (object == NULL) {
            continue;
        }
        classId = object->classId;
        if (classId == 0x216A || classId == 0x2691 ||
            (classId == 0x2429 && current_level == 0x2574) ||
            classId == 0x20FD || classId == 0x2703 || classId == 0x2505) {
            scripted_scene_moby_pulse_color(index, 150, 0, 0);
        }
        if (object->classId == 0x216A || object->classId == 0x2691) {
            scripted_scene.objects[index]->flags |= 0x1000;
        }
        if (object->classId == 0xA) {
            Moby *current = scripted_scene.objects[index];
            if (scripted_scene.mode == 2) {
                current->flags |= 0x1000;
            } else {
                current->flags |= 0x1002;
            }
            scripted_scene_moby_pulse_color(index, 110, 0x80306629, 0x8058B856);
        }
        if (object->classId == 0x243D) {
            scripted_scene_moby_pulse_color(index, 360, 0xC0808080, 0x80505050);
        }
        if (object->classId == 0x247F || object->classId == 0x24D9 ||
            object->classId == 0x24D5) {
            scripted_scene_moby_pulse_color(index, 90, 0xFFC0C0C0, 0xB0505050);
        }
    }

    scene_update_effects_by_mode_l15();
    exhaust_flames_set_enabled(0);
    player = hero_list[0];
    slot = hero_list;
    remaining = 9;
    do {
        ++slot;
        --remaining;
        if (player != NULL) {
            player->moby->f31 = 0;
        }
        player = *slot;
    } while (remaining >= 0);
}
