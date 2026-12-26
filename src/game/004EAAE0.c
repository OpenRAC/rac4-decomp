#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct Hero Hero;
extern Hero *local_hero_get(s32);
extern s32 func_00515718(Hero *);
extern s32 game_state;
extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);
extern void lod_set_distances_for_zoom(s32);
/* When func_00515718 returns 5 for the hero (the first hero by default) and the game state is 8,
   starts an effect with fixed timing values and calls `lod_set_distances_for_zoom`(1). */
void func_004EAAE0(Hero *hero)
{
    if (!hero)
        hero = local_hero_get(0);
    if (func_00515718(hero) == 5 && game_state == 8) {
        camera_set_fov(0, 0, 3, 1.11002934f, 0.005f, 0.2f, 0.0f);
        lod_set_distances_for_zoom(1);
    }
}
