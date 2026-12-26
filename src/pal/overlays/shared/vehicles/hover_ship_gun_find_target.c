/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    Moby *f10;
} Link;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Link *class_data;
    u8 pad28[0x98 - 0x28];
    Moby *collision;
};

typedef struct {
    u8 pad0[0x230];
    Moby *targets[12];
    u8 pad260[6];
    u8 lock_delay;
    u8 f267;
    u8 pad268[0x18];
    vu0_q muzzle_offset;
} Shooter;

typedef struct Hero Hero;

extern s32 is_multiplayer;
extern Moby *weapon_target_get(Hero *, vu0_q *, vu0_q *, s32, Moby **, f32, f32, f32, f32, f32);
extern s32 vehicle_gun_add_target(Moby *, Shooter *, Moby *);
extern s32 timer_tick_byte(void *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);

/* Find the target of the moby's shot among the shooter's targets and start the shot's effect when it is due. */
Moby *hover_ship_gun_find_target(Moby *moby, Shooter *shooter, vu0_q velocity, Hero *hero, s32 ready, s32 atMoby) {
    Moby *list[16];
    vu0_q point;
    Moby *found;
    s32 total;
    s32 count;
    s32 i;
    s32 j;

    total = is_multiplayer == 1 ? 6 : 12;
    count = 0;
    for (i = 0; i < total; i++) {
        Moby *target = shooter->targets[i];

        if (target != 0) {
            for (j = 0; j < count; j++) {
                if (list[j] == target) break;
            }
            if (j >= count) {
                list[count++] = target;
                target->collision = 0;
            }
        }
    }
    list[count] = 0;
    if (atMoby) {
        point = moby->position;
    } else {
        vu0_q offset = shooter->muzzle_offset;

        point = vu0_add_xyz(moby->position, offset);
    }
    moby->collision = 0;
    found = weapon_target_get(hero, &point, &velocity, 0, list, 0.08726646f, 0.17453292f, 70.0f, 0.6981317f, 0.2617994f);
    for (j = 0; j < count; j++) {
        Moby *target = list[j];

        target->collision = target->class_data->f10;
    }
    if (found == 0) {
        found = weapon_target_get(hero, &point, &velocity, 0, 0, 0.08726646f, 0.17453292f, 70.0f, 0.6981317f, 0.2617994f);
    }
    moby->collision = moby->class_data->f10;
    timer_tick_byte(&shooter->f267);
    if (timer_tick_byte(&shooter->lock_delay) && ready && vehicle_gun_add_target(moby, shooter, found)) {
        shooter->lock_delay = 3;
        shooter->f267 = 0xC;
        sound_play_moby_pal(9, 0, moby);
    }
    return found;
}
