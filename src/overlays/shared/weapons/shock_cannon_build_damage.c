/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x26E4];
    u8 *inventory;
    u8 pad26E8[0x2FB0 - 0x26E8];
    f32 damage_multiplier;
} ShooterHero;

typedef struct {
    u8 pad0[0x40];
    ShooterHero *player;
} WeaponVars;

typedef struct {
    u8 pad0[0xAC];
    WeaponVars *vars;
    u8 padB0[0x8];
    s32 fB8;
    u16 class_id;
} WeaponMoby;

typedef struct {
    vu0_q push;
    void *source_moby;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 source_class;
    f32 amount;
    s32 f20;
    s32 pad24;
    s32 f28;
} DamageRecord;

typedef struct {
    u8 pad0[0xC0];
    vu0_q fC0;
} MobyBasisView;

typedef struct {
    u8 pad0[0x2EF0];
    MobyBasisView *moby;
} CurrentHero;

extern CurrentHero *current_hero;
extern f32 damage_bonus_per_mod[2];
extern void *weapon_def_get(s32 arg0, s32 arg1);
extern f32 weapon_get_level_value(s32 p0, s32 p1, s32 p2, s32 p3);
extern s16 weapon_get_omega_mod(u8 *a0, s32 a1);
extern s32 alpha_mod_installed_count(const u8 *inventory, s32 slot, s32 kind);

/* Fills an effect record from the actor and sets its flags from the owner's slot-3 inventory entries. */
void shock_cannon_build_damage(WeaponMoby *actor, DamageRecord *out)
{
    WeaponVars *owner;
    s32 extra;

    owner = actor->vars;
    out->source_moby = actor;
    out->flags = 0x801;
    out->f18 = out->f20 = 1;
    out->f19 = ((u8 *)weapon_def_get(3, 0))[0x2F];
    out->source_class = actor->class_id;
    out->amount = weapon_get_level_value((s32)owner->player->inventory, 3, 0, (s32)owner->player->damage_multiplier);
    out->f28 = 0;
    out->push = current_hero->moby->fC0;
    if (weapon_get_omega_mod(owner->player->inventory, 3) == 3)
        out->flags |= 0x800000;
    if (weapon_get_omega_mod(owner->player->inventory, 3) == 7)
        out->flags |= 0x80;
    if (weapon_get_omega_mod(owner->player->inventory, 3) == 8)
        out->flags |= 0x40;
    if (weapon_get_omega_mod(owner->player->inventory, 3) == 6)
        out->flags |= 0x100;
    if (weapon_get_omega_mod(owner->player->inventory, 3) == 5)
        out->flags |= 0x400;
    extra = alpha_mod_installed_count(owner->player->inventory, 3, 4);
    if (extra > 0) {
        out->flags |= 0x20;
        out->push = vu0_scale_f(out->push, extra * damage_bonus_per_mod[0] + 1.0f);
        out->f19 += extra;
    }
}
