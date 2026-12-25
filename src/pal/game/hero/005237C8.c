/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Type1 Type1;
typedef struct HeroMethods HeroMethods;
typedef struct Type3 Type3;
struct HeroMethods {
    char _p0[0x3C];
    s32 (*f3C)(Type1 *, s32, s32, s32, s32);
};
struct Type3 {
    char _p0[0x30];
    s16 f30;
};

extern u128 vector_limit_length(u128, f32);
extern void func_005179B0(Type1 *arg0);
extern void hero_set_anim(void *, s32, s32, s32, f32);
extern Type3 *func_0054A290(s32 arg0, s32 arg1);
extern f32 seconds_per_frame;

/* When flags at 0x265A and 0x2658 are set and the current weapon matches the one at 0x2DD8,
   switches the hero to state 0, slows the velocity and plays the weapon's animation. Returns 1
   on success; for another weapon it calls func_005179B0. */
s32 func_005237C8(u8 *hero)
{
    s32 weapon_id;
    s32 anim_id;
    f32 speed_factor;
    f32 max_speed;

    if (hero[0x265A] == 0 || hero[0x2658] == 0 || hero[0x2660] != 0) {
        return 0;
    }
    weapon_id = -1;
    if (*(s32 *)(hero + 0x2314) == 2) {
        weapon_id = *(s32 *)(hero + 0x2318);
    }
    if (weapon_id == *(s32 *)(hero + 0x2DD8)) {
        if (*(s32 *)(hero + 0x60C) < 5) {
            return 0;
        }
        anim_id = func_0054A290(weapon_id, 0)->f30;
        if ((*(HeroMethods **)(hero + 0x14))->f3C((Type1 *)hero, 0, 0, 0, 1) != 0) {
            speed_factor = 1.5f;
            *(u128 *)(hero + 0x1A0) = vector_limit_length(*(u128 *)(hero + 0x1A0), seconds_per_frame * speed_factor * *(f32 *)(hero + 0x25C4));
            max_speed = seconds_per_frame * speed_factor * *(f32 *)(hero + 0x25C4);
            *(f32 *)(hero + 0x1784) = max_speed < *(f32 *)(hero + 0x1784) ? max_speed : *(f32 *)(hero + 0x1784);
            hero_set_anim(hero, anim_id, 0, 0, 9.0f);
            *(s32 *)(hero + 0x2DD4) = anim_id;
            return 1;
        }
    } else {
        func_005179B0((Type1 *)hero);
    }
    return 0;
}
