#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;
typedef struct Entity Entity;
typedef struct Vars Vars;
typedef struct HeroVtable {
    u8 unknown0[0x4C];
    s32 (*identifier)(Hero *hero);
} HeroVtable;
struct Hero {
    u8 unknown0[0x14];
    HeroVtable *vtable;
    u8 unknown18[0x25B4];
    s32 state;
    u8 unknown25D0[0x9D];
    u8 active;
};
struct Entity {
    u8 unknown0[0x20];
    u8 state;
    u8 unknown21[2];
    u8 mode;
    u8 unknown24[0x88];
    void *vars;
    u8 unknownB0[0xC];
    s16 classId;
};
struct Vars {
    Entity *target;
    u8 unknown4[8];
    Hero *hero;
    u8 unknown10[0x10];
    Entity *effect;
    u8 unknown24[0xA];
    u8 active;
};

extern s32 current_view;
extern void mine_launcher_draw_ribbons(Entity *entity);
extern void mine_launcher_draw_pulse_sphere(Entity *entity);
extern Hero *func_00511D08(Hero *hero);
extern void weapon_landing_marker_draw(void *first, void *second, s32 flags, s32 reserved, Hero *hero, f32 scale);

/* Draw callback of the beam moby: draws its records and, when its owner is the local player's
   active weapon, adds the effect between two points of the target object. */
void mine_launcher_draw(Entity *moby)
{
    Vars *vars;
    Hero *hero;

    if (!moby || moby->state == 0xFE || moby->state == 0xFD) {
        return;
    }
    vars = moby->vars;
    hero = vars->hero;
    if (moby->mode >= 0x40) {
        mine_launcher_draw_ribbons(moby);
    }
    if (!vars->target || vars->target->state == 0xFE ||
        vars->target->state == 0xFD || vars->target->classId != 0x1099) {
        return;
    }
    if (moby->mode >= 0x40) {
        mine_launcher_draw_pulse_sphere(moby);
    }
    if (!hero || !hero->active) {
        return;
    }
    if (hero->vtable->identifier(hero) != current_view || moby->state != 4 ||
        vars->hero->state == 0xE || !vars->effect || !hero->active || !vars->active) {
        return;
    }
    {
        u32 effect = (u32)vars->effect->vars;
        void *first = (void *)(effect + 0xF0);
        void *second = (void *)(effect + 0x100);
        Hero *activeHero = func_00511D08(hero);
        weapon_landing_marker_draw(first, second, 0, 1, activeHero, 1.0f);
    }
}
