/* cflags: @divpad -mvu0-use-vf0-vf5 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    s32 f10;
} ClassA;
typedef struct {
    u8 pad00[0xC];
    u8 fC;
    u8 pad0D[0x10 - 0xD];
    s32 f10;
    u8 pad14[0x44 - 0x14];
    u16 f44;
} Info;
typedef struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[4];
    Info *info;
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    s16 f32;
    u16 mode_bits;
    u8 pad36[0x98 - 0x36];
    s32 f98;
    u8 pad9C[0xA8 - 0x9C];
    s32 fA8;
    u8 *vars;
    u8 padB0[0xE0 - 0xB0];
    vu0_q fE0;
    f32 fF0;
    f32 fF4;
    f32 fF8;
} Moby;
typedef struct {
    u8 pad00[0xE8];
    Moby *child;
    Moby *glow;
} Vars;

extern s32 pickup_get_display_class(Moby *);
extern s32 pickup_is_health(Moby *);
extern Moby *moby_spawn_linked_effect(Moby *, s32);
extern s32 pickup_gives_weapon(Moby *);
extern s32 func_L41_004114C8(Moby *);
extern s32 pickup_is_variable_weapon(Moby *);
extern s32 pickup_is_weapon_class(Moby *);
extern Moby *moby_spawn(s32, s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_update_bounds(Moby *);

/* v scaled to a length; a zero vector stays zero. */
/* Spawns the child moby (glow or fitting) of a structure, unless it already has one. */
void pickup_spawn_display_model(Moby *parent)
{
    Vars *vars = (Vars *)parent->vars;
    s32 cls;
    Moby *child;
    Moby *glow;
    vu0_q tmp;

    if (vars->child != NULL) {
        return;
    }
    cls = pickup_get_display_class(parent);
    {
        vu0_q dir = parent->fE0;

        dir = vu0_resize_at(&dir, 0.75f);
        tmp = dir;
    }
    if (pickup_is_health(parent)) {
        glow = moby_spawn_linked_effect(parent, 0);
        glow->pos = vu0_add_xyz(glow->pos, tmp);
        glow->f32 = parent->f32 * 0.8f;
        vars->child = glow;
        return;
    }
    if (pickup_gives_weapon(parent) == 0 && func_L41_004114C8(parent) == 0 && pickup_is_variable_weapon(parent) == 0) {
        return;
    }
    child = moby_spawn(cls, 0);
    child->fA8 = 0;
    child->mode_bits &= 0xFFFD;
    child->f30 = parent->f30;
    child->f32 = parent->f32;
    child->pos = parent->pos;
    child->fF0 = 0.0f;
    child->pos = vu0_add_xyz(child->pos, tmp);
    child->fF8 = 0.0f;
    if (pickup_is_weapon_class(parent) != 0 || pickup_is_variable_weapon(parent) != 0) {
        child->fF4 = -1.57f;
    }
    if (parent->fF0 != 0.0f) {
        child->fF4 += parent->fF0;
    } else if (parent->fF4 != 0.0f) {
        child->fF4 += parent->fF4;
    }
    child->mode_bits &= 0xFFBE;
    child->mode_bits |= child->info->f44 & 0x1000;
    child->f98 = child->info->f10;
    if (child->info->fC >= 2) {
        moby_set_anim(child, 1, 0, 0.0f);
    }
    moby_update_bounds(child);
    vars->child = child;
}
