/* cflags: @divpad -mvu0-use-vf0-vf6 */
/* PAL counterpart of func_L01_003EA770. */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x634];
    Moby *f634;
    u8 pad638[0x266D - 0x638];
    u8 is_local;
    u8 pad266E[0x26E4 - 0x266E];
    s32 items;
    u8 pad26E8[0x2F00 - 0x26E8];
    void *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 index;
    u8 pad2F14[0x2FB0 - 0x2F14];
    f32 damage_multiplier;
} Player;

typedef struct {
    vu0_q muzzle;
    u8 pad10[0x44 - 0x10];
    s32 rumble;
    Player *player;
    u8 pad4C[0x56 - 0x4C];
    s16 f56;
} StraightShotWeaponVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x48 - 0x20];
    f32 rate;
    u8 pad4C[0x54 - 0x4C];
    u8 frame;
    u8 pad55[0xAC - 0x55];
    StraightShotWeaponVars *vars;
    u8 padB0[0xD0 - 0xB0];
    vu0_q back;
};

typedef struct {
    u8 pad0[0x28];
    u8 level;
    u8 pad29[0x30 - 0x29];
    s32 id;
    f32 point[3];
    f32 direction[3];
    u8 pad4C[4];
} __attribute__((aligned(16))) Shot;

typedef struct GuberObject {
    u8 pad0[0x14];
    struct {
        u8 pad0[0x10];
        Moby *(*f10)(struct GuberObject *);
    } *vtable;
} GuberObject;

typedef struct {
    u8 pad0[0x210];
    u16 weapon_shot_counts[8][9];
} HeroShotStats;

extern HeroShotStats D_L01_0038EAC0;
extern s32 D_L01_0021E8A4;
extern s32 D_L01_002206E8;
/* Two offsets and the pointers to them, in the disc's order: the first is this function's. The constants of the code follow. */
typedef struct {
    f32 f[4];
} __attribute__((aligned(16))) Offset;

Offset D_00220EC0 = { { 0.0f, -1.0f, 0.0f, 0.0f } };
const vu0_q *D_00220ED0 = (const vu0_q *)&D_00220EC0;
Offset D_00220EE0 = { { 1.0f, -0.5f, 0.7f, 0.0f } };
const vu0_q *joint_spark_axis = (const vu0_q *)&D_00220EE0;
extern vu0_q D_L01_00242460;
extern u8 straight_shot_rumble_pattern[];
extern s32 weapon_get_stat_column(s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern s32 omega_mod_allows_weapon_pal(s32, s32);
extern void omega_mod_unlock(s32, s32, s32, s32);
extern GuberObject *guber_find_by_id(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void hero_equip_item_mobys(Player *, s32);
extern s32 rumble_start(void *, void *);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern s32 hero_aim_is_blocked(vu0_q, vu0_q, Moby *, Player *);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern Moby *straight_shot_spawn(Moby *, Player *, const vu0_q *, const vu0_q *, f32, s32, s32, s32, s32, s32);
extern s32 player_update_effect_detail_rating_ntsc(Player *);
extern void moby_joint_spark_emit(Moby *);
extern void flash_spawn(Moby *, vu0_q, f32, f32, f32, const vu0_q *, s32, u32, u32);
extern void straight_shot_muzzle_flames_spawn(Moby *);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Finds the moby of a network id. */
static __inline__ Moby *moby_of(s32 id) {
    GuberObject *body = guber_find_by_id(id);

    return body ? body->vtable->f10(body) : 0;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Three floats held in registers as a vector. */
static __inline__ vu0_q vec3_of(const f32 *p) {
    f32 x = p[0], y = p[1], z = p[2];

    return vu0_join(vu0_pair_mixed(x, y), vu0_z_and_zero(z));
}

/* Fires a shot at a target or along the given direction: counts it, starts it in front of a wall that is in the way, and
 * takes the level of a remote player's weapon over. */
void straight_shot_weapon_fire(Moby *moby, Player *player, Shot shot) {
    vu0_q place, way;
    StraightShotWeaponVars *vars = moby->vars;
    Moby *target;
    s32 hit;
    s32 state;
    s32 at_place;

    hero_equip_item_mobys(player, -1);
    D_L01_0038EAC0.weapon_shot_counts[player->index][weapon_get_stat_column(2)]++;
    moby->rate = 3.0f;
    state = moby->frame;
    if (state != 2) {
        moby_set_anim(moby, 2, 0, 0.0f);
        moby->rate = 3.0f;
    }
    state = 1;
    /* FAKEMATCH: this value is never read. Flow deletes the load, but the empty branch round it stays through the
     * schedulers and ends a basic block between the constant and its store; without it `lui` of the next call's
     * argument is issued beside `li` and the store comes one place too late. */
    if (moby != 0) {
        hit = moby->frame;
    }
    vars->f56 = state;
    vars->rumble = rumble_start(straight_shot_rumble_pattern, player->pad);
    at_place = 0;
    target = 0;
    if (shot.id != D_L01_002206E8) {
        target = moby_of(shot.id);
    }
    place = vars->muzzle;
    if (target != 0) {
        const f32 *point = shot.point;
        vu0_q center;

        /* FAKEMATCH: at_place is always 0. gcse sees that and removes the test, but the first cse pass ends its block here
         * and so does not write the address of point[0] out as the parameter's, which would keep a second copy of the
         * parameter's address in a saved register. */
        if (at_place) {
            center = place;
        } else {
            center = target->position;
        }
        way = vu0_resize_copy(
            vu0_sub_xyz(
                vu0_add_xyz(join(vu0_load_pair(point[0], point[1]), vu0_load_pair(point[2], 0)), center), place),
            1.4000001f);
    } else {
        way = unit_of(vec3_of(shot.direction));
        way = vu0_scale_xyz(way, vu0_const_x(0x3FB33334));
    }
    sound_play_moby_pal(3, 0, moby);
    if (coll_test_line(&moby->position, &place, 0, vars->player->f634, 0) != 0) {
        vu0_q toward = vu0_sub_xyz(D_L01_00242460, moby->position);
        f32 length = length_of(toward) - 0.05f;

        {
            vu0_q ones, squares, sum, scale, r, out;
            vu0_q saved[2];
            s32 word, state_q, acc;

            ones = vu0_ones();
            squares = vu0_mul(toward, toward);
            word = vu0_word(length);
            sum = vu0_sum_acc(squares, ones, acc);
            scale = vu0_word_x(word);
            r = toward;
            vu0_rsqrt_by(scale, sum, state_q);
            saved[0] = sum;
            if (vu0_low_word(sum)) {
                vu0_resize_product(out, r, state_q);
            } else {
                out = vu0_clear_xyz(toward);
            }
            place = vu0_add_xyz(out, moby->position);
        }
        way = vu0_resize_at(&moby->back, -1.4000001f);
    }
    if (D_L01_0021E8A4 == 1 && player->is_local == 0) {
        u8 level = shot.level / 10;

        if (level != 0 && weapon_get_omega_mod(player->items, 2) != level && omega_mod_allows_weapon_pal(2, level) != 0) {
            omega_mod_unlock(player->items, level, -1, 2);
        }
    }
    hit = hero_aim_is_blocked(place, unit_of(way), moby, vars->player) != 0;
    straight_shot_spawn(moby, player, &place, &way, weapon_get_level_value(player->items, 2, 0, (s32)vars->player->damage_multiplier), 0x801, 0, 0, hit, 0);
    if (player != 0 && player_update_effect_detail_rating_ntsc(player) >= 2) {
        moby_joint_spark_emit(moby);
    }
    flash_spawn(moby, vu0_unit_r(), 0.3f, 0.7f, 0.75f, D_00220ED0, 0, 0, 0);
    straight_shot_muzzle_flames_spawn(moby);
}
