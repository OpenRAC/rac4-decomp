/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x26E4];
    void *inventory;
} Player;

typedef struct {
    u8 pad00[0x40];
    vu0_q velocity;
    f32 spin[4];
    u8 pad60[0x10];
    vu0_q axis;
    u8 pad80[0x10];
    Player *owner;
    s32 thrower;
    u8 kind;
    s16 delay;
    s32 life;
    s32 effect;
    s32 shot;
    s32 extra;
    s32 padAC;
    s32 power;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    s16 f32;
    u8 pad34[0x3C];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[8];
    s32 launcher;
} Moby;

extern Moby *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 projectile_path_alloc(Moby *, s32, s32, f32, f32, f32);
extern void func_00421AD8(Vars *);
extern void moby_update_bounds(Moby *);
extern s32 weapon_get_level(void *, s32);

/* The rotation that turns nothing. */
static __inline__ vu0_q still_axis(void) {
    vu0_q result[1];

    result[0] = vu0_rotated_axis();
    return result[0];
}

/* Spawns a thrown bomb with its velocity, a random spin and its owners; the level of the owner's weapon gives its power. */
Moby *lob_weapon_bomb_spawn(s32 launcher, vu0_q *position, vu0_q *velocity, s32 shot, s32 thrower, Player *owner, s32 extra, s32 kind) {
    Moby *bomb = moby_spawn(0x108E, 0xC0);
    Vars *vars;
    f32 *spin;
    f32 x, y;
    s32 level;

    if (bomb == 0) {
        return 0;
    }
    bomb->f32 = 0xFF;
    bomb->f30 = 0xFF;
    bomb->f31 = 1;
    bomb->state = 0;
    vars = bomb->vars;
    bomb->position = *position;
    vars->velocity = *velocity;
    bomb->launcher = launcher;
    bomb->scale = 0.01f;
    vars->life = 180;
    x = rand_range(0.05235988274216652f, 0.10471976548433304f);
    y = rand_range(0.05235988274216652f, 0.10471976548433304f);
    vars->spin[0] = x;
    spin = vars->spin;
    spin[1] = y;
    spin[2] = 0.0f;
    spin[3] = 0.0f;
    vars->owner = owner;
    vars->thrower = thrower;
    vars->shot = shot;
    vars->extra = extra;
    vars->kind = kind;
    vars->delay = vars->kind == 1 ? 210 : 0;
    vars->effect = projectile_path_alloc(bomb, 0, 0, 1.0f, 1.0f, 1.0f);
    vars->axis = still_axis();
    func_00421AD8(vars);
    moby_update_bounds(bomb);
    level = weapon_get_level(vars->owner->inventory, 7);
    if (level >= 98) {
        vars->power = 2;
    } else if (level >= 9) {
        vars->power = 1;
    }
    return bomb;
}
