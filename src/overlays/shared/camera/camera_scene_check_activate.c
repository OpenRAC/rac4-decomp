#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 level_camera_records_short;
extern u8 *hero_pointers_short[];
extern s32 func_L00_006F3958(void *);
extern s32 camera_scene_is_triggered(u8 *actor);

/* Returns 1 when not all heroes are out and either the slot state's byte +0x105 is set (for a
   mode other than 0x13) or `camera_scene_is_triggered` accepts the moby. Returns 0 while the moby's +0x94
   word or the state's byte +0x106 is set. */
s32 camera_scene_check_activate(u8 *moby, u8 *other)
{
    u8 *state;
    u8 *hero;
    s32 hero_count;
    s32 out_count;
    s32 i;
    s32 t;
    s32 r;

    state = *(u8 **)((*(s16 *)(moby + 0x84) << 5) + level_camera_records_short + 0x1C);
    if (*(s32 *)(moby + 0x94) != 0) {
        return 0;
    }
    if (state[0x106] == 0) {
        hero = hero_pointers_short[0];
        hero_count = 0;
        out_count = 0;
        i = 0;
        do {
            if (hero != NULL) {
                if (*(s16 *)(hero + 0x420) == 0) {
                    if (*(f32 *)(hero + 0x2E20) <= 0.0f || (t = *(s32 *)(hero + 0x25CC)) == 0x39 || t == 0x68 || t == 0x6A || t == 0x76 || t == 0x7A || t == 0x7B || t == 0x7E || t == 0x7F || t == 0x94 || t == 0x99 || func_L00_006F3958(hero) != 0) {
                        out_count++;
                    }
                }
                hero_count++;
            }
            i++;
            hero = hero_pointers_short[i];
        } while (i < 10);
        if (out_count != hero_count) {
            if (state[0x105] != 0 && *(s16 *)(other + 0x86) != 0x13) {
                return 1;
            }
            if (*(s16 *)(other + 0x7E) != 0 || other[0x7C] < moby[0x7C]) {
                r = camera_scene_is_triggered(moby);
                if (r != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
