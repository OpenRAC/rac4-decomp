/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    s32 f0;
    u8 pad4[0x2669];
    u8 is_local;
    u8 pad266E[0x892];
    s32 f2F00;
    u8 pad2F04[0xC];
    s32 player_index;
} Player;

typedef struct {
    u8 pad0[0x2B8];
    Player *second;
    Player *first;
    u8 pad2C0[0x4C];
    s32 team;
    u8 pad310[0xC];
    f32 damage;
} Rig;

typedef struct {
    u8 pad0[0x2E0];
    Rig *vehicle;
    u8 pad2E4[0x340 - 0x2E4];
    s32 beam_group;
} WalkerVars;

typedef struct {
    u8 pad0[0x90];
    s32 owner;
    u8 pad94[0x18];
    WalkerVars *pvars;
} Moby;

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u32 color;
    u8 pad4[0xC];
} Team;

extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern vu0_q D_003AB8E0[];
vu0_q *walker_beam_muzzle_offsets_ptr = D_003AB8E0;
extern Team shot_colors_l01[];
extern Moby *missile_spawn(Moby *, s32, s32, vu0_q *, vu0_q *, s32, s32, f32, f32, f32, f32, f32);
extern s32 moby_group_create(Moby *);
extern s32 moby_group_add(s32, Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern u32 color_mix_pal(u32, u32, f32);
extern Moby *flash_spawn(Moby *, vu0_q, vu0_q *, s32, u32, u32, f32, f32, f32);
extern void func_L01_004429A0(Moby *, vu0_q, vu0_q *, f32, f32, f32, f32, s32, u32, u32);
extern void rumble_start_id(s32, s32);

/* A vector from its two halves. */
static __inline__ vu0_q four(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* Fires one barrel of a vehicle's gun, with a flash and a flame in the team's colour. Barrels count from 1. */
Moby *walker_fire_beam(Moby *moby, vu0_q position, s32 barrel, s32 kind, s32 flags) {
    WalkerVars *vars = moby->pvars;
    Rig *rig = vars->vehicle;
    Player *player = 0;
    s32 id = -1;
    Vector offset;
    Moby *shot;

    barrel--;
    if (barrel < 0) {
        return 0;
    }
    if (rig->first != 0) {
        player = rig->first;
        id = player->player_index;
    } else if (D_0021E8A4 == 0 && coop_campaign_active == 0 && rig->second != 0) {
        player = rig->second;
        id = player->player_index;
    }
    offset.q = walker_beam_muzzle_offsets_ptr[barrel];
    shot = missile_spawn(moby, kind, barrel + 13, &offset.q, &position, id, flags, 0.040000003f, 0.8000001f, 15.0f, rig->damage, 0.0f);
    if (shot != 0) {
        Moby *flash;
        u32 inner, outer;
        vu0_q front, place;

        if (player != 0) {
            shot->owner = player->f0;
        }
        if (vars->beam_group == 0xFF) {
            vars->beam_group = moby_group_create(shot);
        } else {
            moby_group_add(vars->beam_group, shot);
        }
        sound_play_moby_pal(2, 0, moby);
        inner = color_mix_pal(shot_colors_l01[rig->team].color | 0x80000000, 0x80808080, 0.25f);
        outer = color_mix_pal(shot_colors_l01[rig->team].color | 0xA0000000, 0xA0808080, 0.25f);
        place = four(vu0_pair_const_q(0x3C23D70A, 0), vu0_pair_const_q(0, 0x3F800000));
        front = unit_of(walker_beam_muzzle_offsets_ptr[barrel]);
        flash = flash_spawn(moby, place, &front, barrel + 13, inner, outer, 0.3f, 0.75f, 5.0f);
        if (flash != 0) {
            vu0_q back;

            inner = color_mix_pal(shot_colors_l01[rig->team].color | 0x20000000, 0x20808080, 0.5f);
            outer = color_mix_pal(shot_colors_l01[rig->team].color | 0x70000000, 0x70808080, 0.5f);
            back = four(vu0_pair_const_q(0xBF800000, 0), vu0_pair_const_q(0, 0));
            place = four(vu0_pair_const_q(0xBD4CCCCD, 0), vu0_pair_const_q(0, 0x3F800000));
            func_L01_004429A0(flash, place, &back, 0.5f, 0.8f, 0.35f, 0.125f, barrel + 19, inner, outer);
        }
        if (rig->first != 0 && rig->first->is_local != 0) {
            rumble_start_id(0x1B, rig->first->f2F00);
        } else if (D_0021E8A4 == 0 && coop_campaign_active == 0 && rig->second != 0) {
            rumble_start_id(0x1B, rig->second->f2F00);
        }
    }
    return shot;
}
